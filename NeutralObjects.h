#pragma once

#include <memory>

#include "NeutralObject.h"

class TreasureChest : public NeutralObject {
public:
    explicit TreasureChest(int gold = 50);

    bool interact(Unit& unit) override;

private:
    const int gold;
    bool collected = false;
};

class Trap : public NeutralObject {
public:
    explicit Trap(int damage = 20);

    bool interact(Unit& unit) override;

private:
    const int damage;
};

class Altar : public NeutralObject {
public:
    Altar();

    Altar(
        std::shared_ptr<IInteractionStrategy> infantryStrategy,
        std::shared_ptr<IInteractionStrategy> archerStrategy,
        std::shared_ptr<IInteractionStrategy> cavalryStrategy
    );

    bool interact(Unit& unit) override;

private:
    std::shared_ptr<IInteractionStrategy> infantryStrategy;
    std::shared_ptr<IInteractionStrategy> archerStrategy;
    std::shared_ptr<IInteractionStrategy> cavalryStrategy;
};

class EnergySource : public NeutralObject {
public:
    EnergySource();

    bool interact(Unit& unit) override;
};
