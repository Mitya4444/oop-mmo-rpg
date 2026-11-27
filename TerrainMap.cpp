#include "TerrainMap.h"

#include <memory>
#include <stdexcept>
#include <utility>

TerrainMap::TerrainMap(int width, int height)
    : width(width > 0 ? width : 0),
      height(height > 0 ? height : 0) {

    cells.resize(this->height);
    neutralObjects.resize(this->height);

    for (int y = 0; y < this->height; ++y) {
        cells[y].reserve(this->width);
        neutralObjects[y].reserve(this->width);

        for (int x = 0; x < this->width; ++x) {
            cells[y].push_back(std::make_shared<Plains>());
            neutralObjects[y].push_back(nullptr);
        }
    }
}

TerrainMap::TerrainMap(TerrainMap&& other) noexcept
    : width(other.width),
      height(other.height),
      cells(std::move(other.cells)),
      neutralObjects(std::move(other.neutralObjects)) {

    other.width = 0;
    other.height = 0;
}

TerrainMap& TerrainMap::operator=(TerrainMap&& other) noexcept {
    if (this != &other) {
        width = other.width;
        height = other.height;
        cells = std::move(other.cells);
        neutralObjects = std::move(other.neutralObjects);

        other.width = 0;
        other.height = 0;
    }

    return *this;
}

TerrainMap TerrainMap::copyTerrain() const {
    TerrainMap copy(width, height);
    copy.cells = cells;
    return copy;
}

bool TerrainMap::setTerrain(
    int x,
    int y,
    std::unique_ptr<Terrain> terrain
) {
    if (!insideBounds(x, y) || !terrain) {
        return false;
    }

    cells[y][x] = std::move(terrain);
    return true;
}

TerrainProxy TerrainMap::getTerrain(int x, int y) const {
    if (!insideBounds(x, y)) {
        throw std::out_of_range("TerrainMap: coordinates out of range");
    }

    return TerrainProxy(cells[y][x]);
}

bool TerrainMap::setNeutralObjectAt(
    int x,
    int y,
    std::unique_ptr<NeutralObject> object
) {
    if (!insideBounds(x, y) || !object) {
        return false;
    }

    neutralObjects[y][x] = std::move(object);
    return true;
}

NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) {
    if (!insideBounds(x, y)) {
        return nullptr;
    }

    return neutralObjects[y][x].get();
}

const NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) const {
    if (!insideBounds(x, y)) {
        return nullptr;
    }

    return neutralObjects[y][x].get();
}

bool TerrainMap::removeNeutralObjectAt(int x, int y) {
    if (!insideBounds(x, y) || !neutralObjects[y][x]) {
        return false;
    }

    neutralObjects[y][x].reset();
    return true;
}

int TerrainMap::getWidth() const {
    return width;
}

int TerrainMap::getHeight() const {
    return height;
}

bool TerrainMap::insideBounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}