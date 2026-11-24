#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "IObserver.h"
#include "Unit.h"
#include "UnitEvent.h"
#include "UnitKind.h"

class GameField;

struct Resources {
    int wood = 0;
    int metal = 0;
    int energy = 0;
    int gold = 0;
};

class Base : public IObserver {
public:
    Base(int x, int y, int health, int maxUnits, int defenseLevel);
    ~Base() override;

    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;
    Base(Base&&) = delete;
    Base& operator=(Base&&) = delete;

    std::shared_ptr<Unit> createUnit(UnitKind type, int x, int y,
                                     GameField& field);
    bool removeUnit(std::size_t unitId);

    void onUnitEvent(const UnitEvent& event) override;

    void takeDamage(int damage);
    bool isDestroyed() const;
    bool canCreateUnit() const;

    void addResources(const Resources& amount);
    const Resources& getResources() const;

    const std::vector<UnitEvent>& getEventLog() const;

    std::size_t getUnitCount() const;
    std::size_t getDestroyedUnitCount() const;

    int getX() const;
    int getY() const;
    int getHealth() const;
    int getMaxUnits() const;
    int getDefenseLevel() const;

private:
    friend class GameField;

    void forgetUnit(Unit& unit) noexcept;

    const std::shared_ptr<const std::size_t> id;
    int x;
    int y;
    int health;
    int maxUnits;
    int defenseLevel;

    Resources resources;

    std::vector<Unit*> units;
    std::size_t destroyedUnitCount = 0;
    std::vector<UnitEvent> eventLog;
};