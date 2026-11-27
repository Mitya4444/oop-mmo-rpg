#include "NeutralObjects.h"

#include <stdexcept>
#include <utility>

#include "Unit.h"
#include "Base.h"
#include "UnitStrategies.h"

// TreasureChest

TreasureChest::TreasureChest(int gold)
    : NeutralObject(),
      gold(gold) {

    if (gold < 0) {
        throw std::invalid_argument(
            "TreasureChest: gold cannot be negative"
        );
    }
}

bool TreasureChest::interact(Unit& unit) {
    Base* base = unit.getBase();
    if (collected || unit.getHealth().isZero() || !base || base->isDestroyed()) {
        return false;
    }

    base->addResources(Resources{0, 0, 0, gold});
    collected = true;
    return true;
}

bool TreasureChest::isCollected() const noexcept {
    return collected;
}

// Trap

Trap::Trap(int damage)
    : NeutralObject(),
      damage(damage) {

    if (damage < 0) {
        throw std::invalid_argument(
            "Trap: damage cannot be negative"
        );
    }
}

bool Trap::interact(Unit& unit) {
    if (unit.getHealth().isZero()) {
        return false;
    }

    unit.takeDamage(damage);
    return true;
}

// Altar

Altar::Altar()
    : Altar(
        std::make_shared<AttackBoostStrategy>(),
        std::make_shared<DefenseBoostStrategy>(),
        std::make_shared<SpeedBoostStrategy>()
    ) {}

Altar::Altar(
    std::shared_ptr<IInteractionStrategy> infantryStrategy,
    std::shared_ptr<IInteractionStrategy> archerStrategy,
    std::shared_ptr<IInteractionStrategy> cavalryStrategy
)
    : NeutralObject(std::move(infantryStrategy)),
      archerStrategy(std::move(archerStrategy)),
      cavalryStrategy(std::move(cavalryStrategy)) {

    if (!strategy ||
        !this->archerStrategy ||
        !this->cavalryStrategy) {

        throw std::invalid_argument(
            "Altar: strategies cannot be null"
        );
    }
}

bool Altar::interact(Unit& unit) {
    if (unit.getHealth().isZero()) {
        return false;
    }

    switch (unit.getKind()) {
    case UnitKind::Infantry:
    case UnitKind::Swordsman:
    case UnitKind::Spearman:
        strategy->apply(unit);
        return true;

    case UnitKind::Archer:
    case UnitKind::LightArcher:
    case UnitKind::HeavyArcher:
        archerStrategy->apply(unit);
        return true;

    case UnitKind::Cataphract:
    case UnitKind::HorseArcher:
        cavalryStrategy->apply(unit);
        return true;

    case UnitKind::Mage:
    case UnitKind::FlyingUnit:
        // Алтарь усиливает только пехоту, лучников и конницу
        return false;
    default:
        return false;
    }
}

// EnergySource

EnergySource::EnergySource()
    : NeutralObject() {}

bool EnergySource::interact(Unit& unit) {
    if (unit.getHealth().isZero()) {
        return false;
    }

    unit.restoreHealth(unit.getMaxHealth());
    return true;
}
