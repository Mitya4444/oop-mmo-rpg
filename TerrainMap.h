#pragma once

#include <memory>
#include <vector>

#include "NeutralObject.h"
#include "Terrain.h"
#include "TerrainProxy.h"

class TerrainMap {
public:
    TerrainMap(int width, int height);

    TerrainMap(const TerrainMap&) = delete;
    TerrainMap& operator=(const TerrainMap&) = delete;

    TerrainMap(TerrainMap&& other) noexcept;
    TerrainMap& operator=(TerrainMap&& other) noexcept;

    TerrainMap copyTerrain() const;

    bool setTerrain(int x, int y, std::unique_ptr<Terrain> terrain);
    TerrainProxy getTerrain(int x, int y) const;

    bool setNeutralObjectAt(
        int x,
        int y,
        std::unique_ptr<NeutralObject> object
    );

    NeutralObject* getNeutralObjectAt(int x, int y);
    const NeutralObject* getNeutralObjectAt(int x, int y) const;

    bool removeNeutralObjectAt(int x, int y);

    int getWidth() const;
    int getHeight() const;

    bool insideBounds(int x, int y) const;

private:
    int width;
    int height;

    std::vector<std::vector<std::shared_ptr<const Terrain>>> cells;
    std::vector<std::vector<std::unique_ptr<NeutralObject>>> neutralObjects;
};