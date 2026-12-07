#include "Unit.h"
#include "GameLog.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <exception>
#include <limits>
#include <stdexcept>

#include "IObserver.h"
#include "UnitEvent.h"
#include "GameField.h"

namespace {
std::size_t generateUnitId() {
    static std::size_t nextId = 1;
    return nextId++;
}
}

Unit::Unit(UnitType type, const Health& health, const Armor& armor,
           const Attack& attack, int x, int y)
    : health(health),
      armor(armor),
      attackPower(attack),
      position{x, y},
      id(generateUnitId()),
      typeInfo(UnitTypeInfo::getInfo(type)),
      temporaryBonuses(),
      terrainSpeedModifier(1.0),
      terrainDefenseBonus(0) {}

void Unit::subscribe(IObserver& observer) {
    if (std::find(observers.begin(), observers.end(), &observer) == observers.end()) {
        observers.push_back(&observer);
    }
}

void Unit::unsubscribe(IObserver& observer) {
    if (activeEvent) {
        for (IObserver*& entry : observers) {
            if (entry == &observer) {
                entry = nullptr;
            }
        }
        return;
    }

    observers.erase(
        std::remove(observers.begin(), observers.end(), &observer),
        observers.end()
    );
}

void Unit::notify(const UnitEvent& event) {
    if (activeEvent) {
        throw std::logic_error("Unit: nested notification");
    }
    if (event.unitId != id ||
        (event.type == UnitEventType::Destroyed && !health.isZero())) {
        throw std::invalid_argument("Unit: invalid event");
    }

    activeEvent = &event;
    const std::size_t count = observers.size();
    std::exception_ptr error;

    // Новые подписчики получат следующее событие, удалённые пропускаются
    for (std::size_t i = 0; i < count; ++i) {
        IObserver* observer = observers[i];
        if (!observer) {
            continue;
        }
        try {
            observer->onUnitEvent(event);
        }
        catch (...) {
            if (!error) {
                error = std::current_exception();
            }
        }
    }

    observers.erase(std::remove(observers.begin(), observers.end(), nullptr), observers.end());
    activeEvent = nullptr;
    if (error) {
        std::rethrow_exception(error);
    }
}

std::size_t Unit::getId() const {
    return id;
}

Base* Unit::getBase() const {
    return base;
}

UnitType Unit::getKind() const {
    return typeInfo.type;
}

const UnitTypeInfo& Unit::getTypeInfo() const {
    return typeInfo;
}

double Unit::getBaseSpeed() const {
    return typeInfo.baseSpeed;
}

double Unit::getCurrentSpeed() const {
    double speed = typeInfo.baseSpeed * terrainSpeedModifier;

    for (const TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Speed) {
            speed *= bonus.multiplier;
        }
    }

    return speed;
}

int Unit::getEffectiveAttack() const {
    int result = attackPower.getValue() + researchAttackBonus;

    for (const TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Attack) {
            result += bonus.amount;
        }
    }

    return result;
}

int Unit::getEffectiveDefense() const {
    int result = armor.getValue() + terrainDefenseBonus;

    for (const TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Defense) {
            result += bonus.amount;
        }
    }

    return result;
}

int Unit::getMaxHealth() const {
    return health.getMaxValue();
}

void Unit::restoreHealth(int amount) {
    if (!health.isZero()) {
        const int previousHealth = health.getValue();
        health.increase(amount);
        if (field && health.getValue() > previousHealth) {
            recordGameLog(field->logger_, "INFO", UnitLogSource{*this}, "Restored ",
                          health.getValue() - previousHealth, " HP to ", *this);
        }
    }
}

void Unit::addTemporaryAttackBonus(int amount, int duration) {
    if (health.isZero() || amount <= 0) {
        return;
    }

    if (duration <= 0) {
        throw std::invalid_argument("Attack bonus duration must be positive");
    }

    if (amount > std::numeric_limits<int>::max() - attackPower.getValue() - researchAttackBonus) {
        throw std::overflow_error("Unit: attack bonus overflow");
    }

    for (TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Attack) {
            bonus.amount = amount;
            bonus.turnsRemaining = duration;
            bonus.justApplied = true;
            return;
        }
    }

    temporaryBonuses.push_back({TemporaryBonus::Type::Attack, amount, 1.0, duration});
}

void Unit::addTemporaryDefenseBonus(int amount, int duration) {
    if (health.isZero() || amount <= 0) {
        return;
    }

    if (duration <= 0) {
        throw std::invalid_argument("Defense bonus duration must be positive");
    }

    if (amount > std::numeric_limits<int>::max() - armor.getValue() - terrainDefenseBonus) {
        throw std::overflow_error("Unit: defense bonus overflow");
    }

    for (TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Defense) {
            bonus.amount = amount;
            bonus.turnsRemaining = duration;
            bonus.justApplied = true;
            return;
        }
    }

    temporaryBonuses.push_back({TemporaryBonus::Type::Defense, amount, 1.0, duration});
}

void Unit::addTemporarySpeedMultiplier(double multiplier, int duration) {
    if (health.isZero()) {
        return;
    }

    if (!std::isfinite(multiplier) || multiplier <= 0.0) {
        throw std::invalid_argument("Unit: invalid speed multiplier");
    }

    if (duration <= 0) {
        throw std::invalid_argument("Speed bonus duration must be positive");
    }

    const double speed = getBaseSpeed() * terrainSpeedModifier * multiplier;
    if (!std::isfinite(speed) || speed <= 0.0) {
        throw std::overflow_error("Unit: speed bonus overflow");
    }

    for (TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Speed) {
            bonus.multiplier = multiplier;
            bonus.turnsRemaining = duration;
            bonus.justApplied = true;
            return;
        }
    }

    temporaryBonuses.push_back({TemporaryBonus::Type::Speed, 0, multiplier, duration});
}

void Unit::setTerrainModifiers(double speedModifier, int defenseBonus) {
    if (!std::isfinite(speedModifier) || speedModifier <= 0.0 ||
        defenseBonus < 0) {
        throw std::invalid_argument("Unit: invalid terrain modifiers");
    }

    double resultingSpeed = typeInfo.baseSpeed * speedModifier;

    for (const TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.type == TemporaryBonus::Type::Speed) {
            resultingSpeed *= bonus.multiplier;
        }
    }

    if (!std::isfinite(resultingSpeed) || resultingSpeed <= 0.0) {
        throw std::overflow_error("Unit: terrain speed modifier overflow");
    }

    const int defenseWithoutTerrain =
        getEffectiveDefense() - terrainDefenseBonus;

    if (defenseBonus >
        std::numeric_limits<int>::max() - defenseWithoutTerrain) {
        throw std::overflow_error("Unit: terrain defense bonus overflow");
    }

    terrainSpeedModifier = speedModifier;
    terrainDefenseBonus = defenseBonus;
}


std::size_t Unit::advanceTurn() {
    for (TemporaryBonus& bonus : temporaryBonuses) {
        if (bonus.justApplied) {
            bonus.justApplied = false;
        } else {
            --bonus.turnsRemaining;
        }
    }

    const std::size_t previousCount = temporaryBonuses.size();

    temporaryBonuses.erase(
        std::remove_if(
            temporaryBonuses.begin(),
            temporaryBonuses.end(),
            [](const TemporaryBonus& bonus) {
                return bonus.turnsRemaining <= 0;
            }
        ),
        temporaryBonuses.end()
    );

    const auto expired = previousCount - temporaryBonuses.size();
    if (field && expired != 0) {
        recordGameLog(field->logger_, "INFO", UnitLogSource{*this}, expired,
                      " temporary bonuses expired for ", *this);
    }
    return expired;
}

std::size_t Unit::getActiveTemporaryBonusCount() const {
    return temporaryBonuses.size();
}

void Unit::clearTemporaryBonuses() {
    temporaryBonuses.clear();
}

Health Unit::getHealth() const {
    return health;
}

Armor Unit::getArmor() const {
    return armor;
}

Attack Unit::getAttack() const {
    return attackPower;
}

int Unit::getX() const {
    return position.x;
}

int Unit::getY() const {
    return position.y;
}

void Unit::updatePosition(int newX, int newY) {
    const Position previous = position;
    position = {newX, newY};
    if (field) {
        recordGameLog(field->logger_, "INFO", UnitLogSource{*this}, "Moved from (",
                      previous.x, ',', previous.y, ") to ", *this);
    }
}

void Unit::performAttack(Unit& target) {
    if (!health.isZero()) {
        // Броня учитывается только в applyDamage у цели
        const int damage = getEffectiveAttack();
        if (field) {
            recordGameLog(field->logger_, "INFO", UnitLogSource{*this}, "Attack on unit #",
                          target.getId(), " with ", *this);
        }
        target.takeDamage(damage);
    }
}

void Unit::applyDamage(int damage) {
    if (activeEvent) {
        throw std::logic_error("Unit: damage during notification");
    }
    if (health.isZero()) {
        return;
    }

    // Юнит должен оставаться живым в памяти до конца обработки урона
    std::shared_ptr<Unit> keepAlive = field ? field->getSharedUnit(getX(), getY()) : nullptr;
    const int defense = getEffectiveDefense();

    if (damage <= defense) {
        return;
    }

    const int previousHealth = health.getValue();

    health.decrease(damage - defense);

    const int actualDamage = previousHealth - health.getValue();

    if (actualDamage <= 0) {
        return;
    }

    const auto timestamp = std::chrono::system_clock::now();
    const auto logger = field ? field->logger_ : std::weak_ptr<ILogger>{};

    std::exception_ptr error;
    try {
        notify(UnitEvent{UnitEventType::Damaged, id, actualDamage, timestamp});
    }
    catch (...) {
        error = std::current_exception();
    }

    if (health.isZero()) {
        try {
            notify(UnitEvent{UnitEventType::Destroyed, id, actualDamage, timestamp});
        }
        catch (...) {
            if (!error) {
                error = std::current_exception();
            }
        }

        if (field) {
            field->removeUnit(getX(), getY());
        }
    }

    recordGameLog(logger, "INFO", UnitLogSource{*this}, "Health: ", previousHealth,
                  " -> ", health.getValue(), " for ", *this);
    recordGameLog(logger, health.isZero() ? "ALERT" : "INFO", "COMBAT",
                  "Damage: ", actualDamage, health.isZero() ? ", destroyed " : " to ", *this);

    if (error) {
        std::rethrow_exception(error);
    }
}

void Unit::copyTemporaryBonusesTo(Unit& target) const {
    target.temporaryBonuses = temporaryBonuses;
    target.researchAttackBonus = researchAttackBonus;
    target.terrainSpeedModifier = terrainSpeedModifier;
    target.terrainDefenseBonus = terrainDefenseBonus;
}