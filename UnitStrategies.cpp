#include "UnitStrategies.h"

#include <cmath>
#include <stdexcept>

#include "Unit.h"

AttackBoostStrategy::AttackBoostStrategy(int bonus, int duration)
    : bonus(bonus),
      duration(duration) {
    if (bonus < 0 || duration <= 0) {
        throw std::invalid_argument("Invalid attack strategy parameters");
    }
}

void AttackBoostStrategy::apply(Unit& unit) const {
    unit.addTemporaryAttackBonus(bonus, duration);
}

DefenseBoostStrategy::DefenseBoostStrategy(int bonus, int duration)
    : bonus(bonus),
      duration(duration) {
    if (bonus <= 0 || duration <= 0) {
        throw std::invalid_argument("Invalid defense strategy parameters");
    }
}

void DefenseBoostStrategy::apply(Unit& unit) const {
    unit.addTemporaryDefenseBonus(bonus, duration);
}

SpeedBoostStrategy::SpeedBoostStrategy(double multiplier, int duration)
    : multiplier(multiplier),
      duration(duration) {
    if (!std::isfinite(multiplier) || multiplier <= 0.0 ||
        duration <= 0) {
        throw std::invalid_argument("Invalid speed strategy parameters");
    }
}

void SpeedBoostStrategy::apply(Unit& unit) const {
    unit.addTemporarySpeedMultiplier(multiplier, duration);
}