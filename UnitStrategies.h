#pragma once

#include "IInteractionStrategy.h"

class AttackBoostStrategy : public IInteractionStrategy {
public:
    explicit AttackBoostStrategy(int bonus = 5, int duration = 3);

    void apply(Unit& unit) const override;

private:
    const int bonus;
    const int duration;
};

class DefenseBoostStrategy : public IInteractionStrategy {
public:
    explicit DefenseBoostStrategy(int bonus = 3, int duration = 3);

    void apply(Unit& unit) const override;

private:
    const int bonus;
    const int duration;
};

class SpeedBoostStrategy : public IInteractionStrategy {
public:
    explicit SpeedBoostStrategy(double multiplier = 1.5, int duration = 3);

    void apply(Unit& unit) const override;

private:
    const double multiplier;
    const int duration;
};