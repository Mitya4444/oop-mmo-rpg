#pragma once

#include "UnitKind.h"

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual const char* getName() const noexcept { return "terrain"; }

    virtual bool isPassable(UnitType type) const = 0;
    virtual double getSpeedModifier(UnitType type) const = 0;
    virtual double getDefenseBonus(UnitType type) const = 0;
};

class Plains : public Terrain {
public:
    const char* getName() const noexcept override { return "plains"; }
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
};

class Forest : public Terrain {
public:
    const char* getName() const noexcept override { return "forest"; }
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
};

class Swamp : public Terrain {
public:
    const char* getName() const noexcept override { return "swamp"; }
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
};

class Mountains : public Terrain {
public:
    const char* getName() const noexcept override { return "mountains"; }
    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;
};