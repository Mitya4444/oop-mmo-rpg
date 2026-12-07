#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <vector>

#include "Unit.h"
#include "Building.h"
#include "TerrainMap.h"

class GameFacade;
class ILogger;
class UnitFactory;
enum class UnitKind;

class GameFieldIterator;
class ConstGameFieldIterator;

class GameField {
public:
    using iterator = GameFieldIterator;
    using const_iterator = ConstGameFieldIterator;

    GameField(int width, int height, int maxUnits);
    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;
    ~GameField();

    bool placeBase(int x, int y);
    bool setTerrain(int x, int y, std::unique_ptr<Terrain> terrain);
    TerrainProxy getTerrain(int x, int y) const;
    bool setNeutralObjectAt(int x, int y, std::unique_ptr<NeutralObject> object);
    const NeutralObject* getNeutralObjectAt(int x, int y) const;
    bool removeNeutralObjectAt(int x, int y);

    const std::vector<Building>& getBuildings() const;
    const Building* getBuilding(std::size_t id) const;

    bool addUnit(const UnitFactory& factory, UnitKind kind, int x, int y);
    bool addUnit(const std::shared_ptr<Unit>& unit);

    bool removeUnit(int x, int y);
    bool moveUnit(int fromX, int fromY, int toX, int toY);
    bool damageUnit(int x, int y, int damage);

    const Unit* getUnit(int x, int y) const;
    const Unit* getUnitById(std::size_t id) const;

    int size() const;
    bool empty() const;
    void clear();

    int getWidth() const;
    int getHeight() const;
    int getMaxUnits() const;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

private:
    friend class GameController;
    friend class GameFacade;
    friend class GameMediator;
    friend class Base;
    friend class Unit;
    friend class GameFieldIterator;
    friend class ConstGameFieldIterator;

    bool isBuildingCell(int x, int y) const;
    bool canBuildAt(int x, int y) const;
    bool addBuilding(const std::string& type, int x, int y);
    bool canPlaceBase(int x, int y) const;
    bool canPlaceBase(const Base& base) const;
    bool placeBase(Base& base);
    bool isBaseCell(int x, int y) const;
    bool applyTerrain(Unit& unit, int x, int y) const;
    NeutralObject* getMutableNeutralObject(int x, int y);
    std::shared_ptr<Unit> getSharedUnit(int x, int y);
    void updateUnitFields() noexcept;
    bool insideBounds(int x, int y) const;

    std::weak_ptr<ILogger> logger_;
    int width;
    int height;
    int maxUnits;
    int unitCount;

    std::vector<std::vector<std::shared_ptr<Unit>>> cells;
    TerrainMap map;
    std::vector<Building> buildings;
    std::size_t nextBuildingId = 1;
    int baseX = -1;
    int baseY = -1;
    std::weak_ptr<const std::size_t> baseId;
    // Метка поля переносится при перемещении, но не при копировании
    std::shared_ptr<const int> identity = std::make_shared<const int>(0);
};

class GameFieldIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Unit;
    using difference_type = std::ptrdiff_t;
    using pointer = Unit*;
    using reference = Unit&;

    GameFieldIterator();

    reference operator*() const;
    pointer operator->() const;

    GameFieldIterator& operator++();
    GameFieldIterator operator++(int);

    bool operator==(const GameFieldIterator& other) const;
    bool operator!=(const GameFieldIterator& other) const;

private:
    friend class GameField;

    GameFieldIterator(GameField* field, int x, int y);
    void skipEmpty();

    GameField* field;
    int x;
    int y;
};

class ConstGameFieldIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Unit;
    using difference_type = std::ptrdiff_t;
    using pointer = const Unit*;
    using reference = const Unit&;

    ConstGameFieldIterator();

    reference operator*() const;
    pointer operator->() const;

    ConstGameFieldIterator& operator++();
    ConstGameFieldIterator operator++(int);

    bool operator==(const ConstGameFieldIterator& other) const;
    bool operator!=(const ConstGameFieldIterator& other) const;

private:
    friend class GameField;

    ConstGameFieldIterator(const GameField* field, int x, int y);
    void skipEmpty();

    const GameField* field;
    int x;
    int y;
};