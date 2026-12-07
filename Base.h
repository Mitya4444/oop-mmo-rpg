#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <vector>

#include "IObserver.h"
#include "Unit.h"
#include "UnitEvent.h"
#include "UnitKind.h"

class GameFacade;
class ILogger;
class GameField;

#include "Resources.h"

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

    bool isDestroyed() const;
    bool canCreateUnit() const;

    void addResources(const Resources& amount);
    bool canSpendResources(const Resources& amount) const noexcept;
    bool spendResources(const Resources& amount) noexcept;
    const Resources& getResources() const;
    bool researchAttack();
    bool hasAttackUpgrade() const;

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
    friend class GameController;
    friend class GameFacade;

    void takeDamage(int damage);

    void forgetUnit(Unit& unit) noexcept;

    const std::shared_ptr<const std::size_t> id;
    std::weak_ptr<const int> fieldIdentity;
    int x;
    int y;
    int health;
    int maxUnits;
    int defenseLevel;

    std::weak_ptr<ILogger> logger_;
    Resources resources;
    bool attackUpgrade = false;

    bool controllerAttached = false;
    std::size_t currentTurn = 0;
    int pendingBaseDamage = 0;

    std::vector<Unit*> units;
    std::size_t destroyedUnitCount = 0;
    std::vector<UnitEvent> eventLog;
};

std::ostream& operator<<(std::ostream& out, const Base& object);
