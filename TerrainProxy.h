#pragma once

#include <memory>

#include "Terrain.h"

class TerrainProxy : public Terrain {
public:
    explicit TerrainProxy(std::shared_ptr<const Terrain> terrain);

    char getSymbol() const;

    bool isPassable(UnitType type) const override;
    double getSpeedModifier(UnitType type) const override;
    double getDefenseBonus(UnitType type) const override;

private:
    std::shared_ptr<const Terrain> realTerrain;
};