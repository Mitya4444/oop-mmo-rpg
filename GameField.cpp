#include "GameField.h"
#include "GameLog.h"

#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

#include "UnitFactory.h"
#include "Base.h"

GameField::GameField(int width, int height, int maxUnits)
    : width(width > 0 ? width : 0),
      height(height > 0 ? height : 0),
      maxUnits(maxUnits > 0 ? maxUnits : 0),
      unitCount(0),
      cells(this->height, std::vector<std::shared_ptr<Unit>>(this->width)),
      map(this->width, this->height) {
    if (width <= 0 || height <= 0 || maxUnits < 0) {
        throw std::invalid_argument("GameField: invalid dimensions or limit");
    }
}

GameField::GameField(const GameField& other)
    : width(other.width),
      height(other.height),
      maxUnits(other.maxUnits),
      unitCount(0),
      cells(other.height, std::vector<std::shared_ptr<Unit>>(other.width)),
      map(other.map.copyTerrain()),
      buildings(other.buildings),
      nextBuildingId(other.nextBuildingId),
      baseX(other.baseX),
      baseY(other.baseY) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (other.cells[y][x]) {
                cells[y][x] = std::shared_ptr<Unit>(other.cells[y][x]->clone());
                cells[y][x]->field = this;
                ++unitCount;
            }
        }
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        GameField temp(other);

        std::swap(width, temp.width);
        std::swap(height, temp.height);
        std::swap(maxUnits, temp.maxUnits);
        std::swap(unitCount, temp.unitCount);
        std::swap(cells, temp.cells);
        std::swap(map, temp.map);
        std::swap(buildings, temp.buildings);
        std::swap(nextBuildingId, temp.nextBuildingId);
        std::swap(baseX, temp.baseX);
        std::swap(baseY, temp.baseY);
        std::swap(baseId, temp.baseId);
        std::swap(identity, temp.identity);
        updateUnitFields();
        temp.updateUnitFields();
    }

    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : width(other.width),
      height(other.height),
      maxUnits(other.maxUnits),
      unitCount(other.unitCount),
      cells(std::move(other.cells)),
      map(std::move(other.map)),
      buildings(std::move(other.buildings)),
      nextBuildingId(other.nextBuildingId),
      baseX(other.baseX),
      baseY(other.baseY),
      baseId(other.baseId),
      identity(std::move(other.identity)) {
    updateUnitFields();
    other.width = 0;
    other.height = 0;
    other.maxUnits = 0;
    other.unitCount = 0;
    other.baseX = -1;
    other.baseY = -1;
    other.baseId.reset();
    other.buildings.clear();
    other.nextBuildingId = 1;
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        clear();

        width = other.width;
        height = other.height;
        maxUnits = other.maxUnits;
        unitCount = other.unitCount;
        cells = std::move(other.cells);
        map = std::move(other.map);
        buildings = std::move(other.buildings);
        nextBuildingId = other.nextBuildingId;
        baseX = other.baseX;
        baseY = other.baseY;
        baseId = other.baseId;
        identity = std::move(other.identity);
        updateUnitFields();

        other.width = 0;
        other.height = 0;
        other.maxUnits = 0;
        other.unitCount = 0;
        other.baseX = -1;
        other.baseY = -1;
        other.baseId.reset();
        other.buildings.clear();
        other.nextBuildingId = 1;
    }

    return *this;
}

GameField::~GameField() {
    clear();
}

bool GameField::isBaseCell(int x, int y) const {
    return x == baseX && y == baseY;
}

bool GameField::canPlaceBase(int x, int y) const {
    return insideBounds(x, y) && !cells[y][x] && !isBuildingCell(x, y) &&
           !map.getNeutralObjectAt(x, y) &&
           (baseX == -1 || isBaseCell(x, y));
}

bool GameField::canPlaceBase(const Base& base) const {
    const auto currentId = baseId.lock();
    const auto boundField = base.fieldIdentity.lock();
    if (boundField && boundField != identity) {
        return false;
    }
    for (const Unit* unit : base.units) {
        if (unit->field != this) {
            return false;
        }
    }
    return (!currentId || currentId == base.id) &&
           canPlaceBase(base.getX(), base.getY());
}

bool GameField::placeBase(Base& base) {
    if (!canPlaceBase(base)) {
        return false;
    }

    baseX = base.getX();
    baseY = base.getY();
    baseId = base.id;
    base.fieldIdentity = identity;
    return true;
}

bool GameField::placeBase(int x, int y) {
    if (!canPlaceBase(x, y)) {
        return false;
    }

    baseX = x;
    baseY = y;
    return true;
}

bool GameField::setTerrain(int x, int y, std::unique_ptr<Terrain> terrain) {
    if (!insideBounds(x, y) || cells[y][x] || isBuildingCell(x, y)) {
        return false;
    }

    const Terrain* changed = terrain.get();
    if (!map.setTerrain(x, y, std::move(terrain))) {
        return false;
    }
    recordGameLog(logger_, "INFO", "ENV", "Terrain changed at (", x, ',', y,
                  ") to ", changed->getName());
    return true;
}

TerrainProxy GameField::getTerrain(int x, int y) const {
    return map.getTerrain(x, y);
}

bool GameField::setNeutralObjectAt(int x, int y, std::unique_ptr<NeutralObject> object) {
    if (isBaseCell(x, y) || isBuildingCell(x, y)) {
        return false;
    }

    return map.setNeutralObjectAt(x, y, std::move(object));
}

const NeutralObject* GameField::getNeutralObjectAt(int x, int y) const {
    return map.getNeutralObjectAt(x, y);
}

NeutralObject* GameField::getMutableNeutralObject(int x, int y) {
    return map.getNeutralObjectAt(x, y);
}

bool GameField::removeNeutralObjectAt(int x, int y) {
    return map.removeNeutralObjectAt(x, y);
}

bool GameField::applyTerrain(Unit& unit, int x, int y) const {
    TerrainProxy terrain = map.getTerrain(x, y);
    if (!terrain.isPassable(unit.getKind())) {
        return false;
    }

    const double speed = terrain.getSpeedModifier(unit.getKind());
    const double defense = terrain.getDefenseBonus(unit.getKind());
    if (!std::isfinite(defense) || defense < 0.0 ||
        defense > std::numeric_limits<int>::max() || std::floor(defense) != defense) {
        throw std::logic_error("GameField: invalid terrain defense bonus");
    }

    unit.setTerrainModifiers(speed, static_cast<int>(defense));
    return true;
}

bool GameField::addUnit(const UnitFactory& factory, UnitKind kind, int x, int y) {
    if (!insideBounds(x, y) || isBaseCell(x, y) || isBuildingCell(x, y) || cells[y][x] != nullptr || unitCount >= maxUnits) {
        return false;
    }

    std::unique_ptr<Unit> unit(factory.createUnit(kind, x, y));

    if (!unit || unit->getX() != x || unit->getY() != y) {
        return false;
    }

    return addUnit(std::shared_ptr<Unit>(std::move(unit)));
}

bool GameField::addUnit(const std::shared_ptr<Unit>& unit) {
    if (!unit || unit->field || unit->getHealth().isZero()) {
        return false;
    }

    const int x = unit->getX();
    const int y = unit->getY();

    if (!insideBounds(x, y) || isBaseCell(x, y) || isBuildingCell(x, y) || cells[y][x] != nullptr || unitCount >= maxUnits) {
        return false;
    }

    if (!applyTerrain(*unit, x, y)) {
        return false;
    }

    cells[y][x] = unit;
    unit->field = this;
    ++unitCount;

    return true;
}

bool GameField::removeUnit(int x, int y) {
    if (!insideBounds(x, y) || cells[y][x] == nullptr) {
        return false;
    }

    std::shared_ptr<Unit> unit = cells[y][x];
    if (unit->base) {
        unit->base->forgetUnit(*unit);
    }
    unit->field = nullptr;
    cells[y][x].reset();
    --unitCount;

    return true;
}

bool GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (!insideBounds(fromX, fromY) ||
        !insideBounds(toX, toY)) {
        return false;
    }

    if (cells[fromY][fromX] == nullptr) {
        return false;
    }

    if (fromX == toX && fromY == toY) {
        return true;
    }

    if (isBaseCell(toX, toY) || isBuildingCell(toX, toY) || cells[toY][toX] != nullptr) {
        return false;
    }

    std::shared_ptr<Unit> unit = cells[fromY][fromX];
    if (!applyTerrain(*unit, toX, toY)) {
        return false;
    }

    cells[fromY][fromX].reset();
    cells[toY][toX] = unit;

    unit->updatePosition(toX, toY);

    return true;
}

bool GameField::damageUnit(int x, int y, int damage) {
    if (!insideBounds(x, y) || cells[y][x] == nullptr) {
        return false;
    }

    cells[y][x]->takeDamage(damage);

    return true;
}

std::shared_ptr<Unit> GameField::getSharedUnit(int x, int y) {
    if (!insideBounds(x, y)) {
        return nullptr;
    }
    return cells[y][x];
}

void GameField::updateUnitFields() noexcept {
    for (auto& row : cells) {
        for (auto& cell : row) {
            if (cell) {
                cell->field = this;
            }
        }
    }
}

const Unit* GameField::getUnit(int x, int y) const {
    if (!insideBounds(x, y)) {
        return nullptr;
    }

    return cells[y][x].get();
}

const Unit* GameField::getUnitById(std::size_t id) const {
    for (const Unit& unit : *this) {
        if (unit.getId() == id) {
            return &unit;
        }
    }

    return nullptr;
}

int GameField::size() const {
    return unitCount;
}

bool GameField::empty() const {
    return unitCount == 0;
}

void GameField::clear() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            removeUnit(x, y);
        }
    }
}

int GameField::getWidth() const {
    return width;
}

int GameField::getHeight() const {
    return height;
}

int GameField::getMaxUnits() const {
    return maxUnits;
}

bool GameField::insideBounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

GameField::iterator GameField::begin() {
    iterator it(this, 0, 0);
    it.skipEmpty();
    return it;
}

GameField::iterator GameField::end() {
    return iterator(this, width, height);
}

GameField::const_iterator GameField::begin() const {
    return cbegin();
}

GameField::const_iterator GameField::end() const {
    return cend();
}

GameField::const_iterator GameField::cbegin() const {
    const_iterator it(this, 0, 0);
    it.skipEmpty();
    return it;
}

GameField::const_iterator GameField::cend() const {
    return const_iterator(this, width, height);
}

GameFieldIterator::GameFieldIterator()
    : field(nullptr), x(0), y(0) {}

GameFieldIterator::GameFieldIterator(GameField* field, int x, int y)
    : field(field), x(x), y(y) {}

GameFieldIterator::reference GameFieldIterator::operator*() const {
    if (field == nullptr || y >= field->height ||
        x >= field->width || field->cells[y][x] == nullptr) {
        throw std::out_of_range("GameFieldIterator: dereference of empty cell");
    }

    return *field->cells[y][x];
}

GameFieldIterator::pointer GameFieldIterator::operator->() const {
    return &operator*();
}

GameFieldIterator& GameFieldIterator::operator++() {
    if (field == nullptr || y >= field->height) {
        return *this;
    }

    ++x;

    if (x >= field->width) {
        x = 0;
        ++y;
    }

    skipEmpty();

    return *this;
}

GameFieldIterator GameFieldIterator::operator++(int) {
    GameFieldIterator previous = *this;
    ++(*this);
    return previous;
}

bool GameFieldIterator::operator==(const GameFieldIterator& other) const {
    return field == other.field && x == other.x && y == other.y;
}

bool GameFieldIterator::operator!=(const GameFieldIterator& other) const {
    return !(*this == other);
}

void GameFieldIterator::skipEmpty() {
    if (field == nullptr) {
        return;
    }

    while (y < field->height) {
        while (x < field->width) {
            if (field->cells[y][x] != nullptr) {
                return;
            }

            ++x;
        }

        x = 0;
        ++y;
    }

    x = field->width;
    y = field->height;
}

ConstGameFieldIterator::ConstGameFieldIterator()
    : field(nullptr), x(0), y(0) {}

ConstGameFieldIterator::ConstGameFieldIterator(const GameField* field, int x, int y)
    : field(field), x(x), y(y) {}

ConstGameFieldIterator::reference ConstGameFieldIterator::operator*() const {
    if (field == nullptr || y >= field->height ||
        x >= field->width || field->cells[y][x] == nullptr) {
        throw std::out_of_range("ConstGameFieldIterator: dereference of empty cell");
    }

    return *field->cells[y][x];
}

ConstGameFieldIterator::pointer ConstGameFieldIterator::operator->() const {
    return &operator*();
}

ConstGameFieldIterator& ConstGameFieldIterator::operator++() {
    if (field == nullptr || y >= field->height) {
        return *this;
    }

    ++x;

    if (x >= field->width) {
        x = 0;
        ++y;
    }

    skipEmpty();

    return *this;
}

ConstGameFieldIterator ConstGameFieldIterator::operator++(int) {
    ConstGameFieldIterator previous = *this;
    ++(*this);
    return previous;
}

bool ConstGameFieldIterator::operator==(const ConstGameFieldIterator& other) const {
    return field == other.field && x == other.x && y == other.y;
}

bool ConstGameFieldIterator::operator!=(const ConstGameFieldIterator& other) const {
    return !(*this == other);
}

void ConstGameFieldIterator::skipEmpty() {
    if (field == nullptr) {
        return;
    }

    while (y < field->height) {
        while (x < field->width) {
            if (field->cells[y][x] != nullptr) {
                return;
            }

            ++x;
        }

        x = 0;
        ++y;
    }

    x = field->width;
    y = field->height;
}

const std::vector<Building>& GameField::getBuildings() const {
    return buildings;
}

const Building* GameField::getBuilding(std::size_t id) const {
    for (const Building& building : buildings) {
        if (building.id == id) {
            return &building;
        }
    }
    return nullptr;
}

bool GameField::isBuildingCell(int x, int y) const {
    for (const Building& building : buildings) {
        if (building.x == x && building.y == y) {
            return true;
        }
    }
    return false;
}

bool GameField::canBuildAt(int x, int y) const {
    return insideBounds(x, y) && !isBaseCell(x, y) && !isBuildingCell(x, y) &&
           !cells[y][x] && !map.getNeutralObjectAt(x, y) &&
           map.getTerrain(x, y).isPassable(UnitKind::Infantry);
}

bool GameField::addBuilding(const std::string& type, int x, int y) {
    if (!canBuildAt(x, y) || nextBuildingId == std::numeric_limits<std::size_t>::max()) {
        return false;
    }
    buildings.push_back({nextBuildingId, type, x, y, {}});
    ++nextBuildingId;
    return true;
}
