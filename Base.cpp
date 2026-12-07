#include "Base.h"
#include "GameLog.h"

#include <algorithm>
#include <chrono>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

#include "UnitFactory.h"
#include "GameField.h"

namespace {
std::size_t generateBaseId() {
    static std::size_t nextId = 1;
    return nextId++;
}

std::unique_ptr<UnitFactory> createFactory(UnitKind type) {
    switch (type) {
    case UnitKind::Infantry:
    case UnitKind::Swordsman:
    case UnitKind::Spearman:
        return std::make_unique<InfantryFactory>();

    case UnitKind::Archer:
    case UnitKind::LightArcher:
    case UnitKind::HeavyArcher:
        return std::make_unique<ArcherFactory>();

    case UnitKind::Cataphract:
    case UnitKind::HorseArcher:
        return std::make_unique<CavalryFactory>();

    case UnitKind::Mage:
        return std::make_unique<MageFactory>();

    case UnitKind::FlyingUnit:
        return std::make_unique<FlyingUnitFactory>();
    }

    throw std::invalid_argument("Base: unknown unit type");
}
}

Base::Base(int x, int y, int health, int maxUnits, int defenseLevel)
    : id(std::make_shared<const std::size_t>(generateBaseId())),
      x(x),
      y(y),
      health(health),
      maxUnits(maxUnits),
      defenseLevel(defenseLevel),
      resources{} {
    if (x < 0 || y < 0 || health < 0 || maxUnits < 0 || defenseLevel < 0) {
        throw std::invalid_argument("Base: invalid characteristics");
    }
}

Base::~Base() {
    while (!units.empty()) {
        forgetUnit(*units.back());
    }
}

std::shared_ptr<Unit> Base::createUnit(UnitKind type, int unitX, int unitY,
                                       GameField& field) {
    if (!canCreateUnit() || unitX < 0 || unitY < 0 ||
        (unitX == x && unitY == y) || !field.canPlaceBase(*this)) {
        return nullptr;
    }

    std::unique_ptr<UnitFactory> factory = createFactory(type);
    std::shared_ptr<Unit> unit(factory->createUnit(type, unitX, unitY));

    if (!unit || unit->getX() != unitX || unit->getY() != unitY) {
        return nullptr;
    }

    if (attackUpgrade) {
        if (unit->getEffectiveAttack() > std::numeric_limits<int>::max() - 5) {
            return nullptr;
        }
        unit->researchAttackBonus = 5;
    }

    if (!field.addUnit(unit)) {
        return nullptr;
    }

    try {
        units.push_back(unit.get());
        unit->base = this;
        unit->subscribe(*this);
        unit->notify(UnitEvent{
            UnitEventType::Created,
            unit->getId(),
            0,
            std::chrono::system_clock::now()
        });
    }
    catch (...) {
        field.removeUnit(unitX, unitY);
        throw;
    }

    field.placeBase(*this);
    recordGameLog(logger_, "INFO", "BASE", "Created ", *unit, " at ", *this);
    return unit;
}

void Base::forgetUnit(Unit& unit) noexcept {
    unit.unsubscribe(*this);
    unit.base = nullptr;
    units.erase(std::remove(units.begin(), units.end(), &unit), units.end());
}

bool Base::removeUnit(std::size_t unitId) {
    for (Unit* unit : units) {
        if (unit->getId() == unitId) {
            return unit->field->removeUnit(unit->getX(), unit->getY());
        }
    }

    return false;
}

void Base::onUnitEvent(const UnitEvent& event) {
    const auto it = std::find_if(
        units.begin(), units.end(),
        [&event](const Unit* unit) {
            return unit->getId() == event.unitId;
        }
    );

    if (it == units.end() || (*it)->activeEvent != &event) {
        return;
    }

    if (event.type == UnitEventType::Destroyed) {
        ++destroyedUnitCount;
        forgetUnit(**it);
    }

    // Учёт гибели важнее записи в журнал
    eventLog.push_back(event);
}

void Base::takeDamage(int damage) {
    if (damage <= defenseLevel || damage <= 0 || isDestroyed()) {
        return;
    }

    health -= damage - defenseLevel;

    if (health < 0) {
        health = 0;
    }
    if (isDestroyed()) {
        recordGameLog(logger_, "ALERT", "BASE", "Destroyed ", *this);
    }
}

bool Base::isDestroyed() const {
    return health == 0;
}

bool Base::canCreateUnit() const {
    return !isDestroyed() &&
           units.size() < static_cast<std::size_t>(maxUnits);
}

void Base::addResources(const Resources& amount) {
    if (amount.wood < 0 || amount.metal < 0 ||
        amount.energy < 0 || amount.gold < 0) {
        throw std::invalid_argument("Base: resource amount cannot be negative");
    }

    const int maxValue = std::numeric_limits<int>::max();

    if (amount.wood > maxValue - resources.wood ||
        amount.metal > maxValue - resources.metal ||
        amount.energy > maxValue - resources.energy ||
        amount.gold > maxValue - resources.gold) {
        throw std::overflow_error("Base: resource amount overflow");
    }

    resources.wood += amount.wood;
    resources.metal += amount.metal;
    resources.energy += amount.energy;
    resources.gold += amount.gold;
}

bool Base::canSpendResources(const Resources& amount) const noexcept {
    return amount.wood >= 0 && amount.wood <= resources.wood &&
           amount.metal >= 0 && amount.metal <= resources.metal &&
           amount.energy >= 0 && amount.energy <= resources.energy &&
           amount.gold >= 0 && amount.gold <= resources.gold;
}

bool Base::spendResources(const Resources& amount) noexcept {
    if (!canSpendResources(amount)) {
        return false;
    }

    resources.wood -= amount.wood;
    resources.metal -= amount.metal;
    resources.energy -= amount.energy;
    resources.gold -= amount.gold;
    return true;
}

const Resources& Base::getResources() const {
    return resources;
}

const std::vector<UnitEvent>& Base::getEventLog() const {
    return eventLog;
}

std::size_t Base::getUnitCount() const {
    return units.size();
}

std::size_t Base::getDestroyedUnitCount() const {
    return destroyedUnitCount;
}

int Base::getX() const {
    return x;
}

int Base::getY() const {
    return y;
}

int Base::getHealth() const {
    return health;
}

int Base::getMaxUnits() const {
    return maxUnits;
}

int Base::getDefenseLevel() const {
    return defenseLevel;
}

bool Base::researchAttack() {
    const Resources cost{0, 0, 0, 50};
    if (isDestroyed() || attackUpgrade || !canSpendResources(cost)) {
        return false;
    }
    for (const Unit* unit : units) {
        if (unit->getEffectiveAttack() > std::numeric_limits<int>::max() - 5) {
            return false;
        }
    }
    for (Unit* unit : units) {
        unit->researchAttackBonus = 5;
    }
    attackUpgrade = true;
    spendResources(cost);
    recordGameLog(logger_, "INFO", "BASE", "Completed attack_upgrade at ", *this);
    return true;
}

bool Base::hasAttackUpgrade() const {
    return attackUpgrade;
}
