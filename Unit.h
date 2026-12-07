
#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "Attributes.h"
#include "IObservable.h"
#include "UnitKind.h"
#include "UnitTypeInfo.h"

class IObserver;
class Base;
class GameField;

struct Position {
    int x;
    int y;
};

class Unit : public IObservable {
public:
    Unit(UnitType type, const Health& health, const Armor& armor,
         const Attack& attack, int x, int y);

    ~Unit() override = default;

    Unit(const Unit&) = delete;
    Unit& operator=(const Unit&) = delete;

    virtual Unit* clone() const = 0;
    virtual std::string getType() const = 0;
    virtual void attack(Unit& target) = 0;
    virtual void takeDamage(int damage) = 0;

    void subscribe(IObserver& observer) override;
    void unsubscribe(IObserver& observer) override;
    void notify(const UnitEvent& event) override;

    std::size_t getId() const;
    Base* getBase() const;
    UnitType getKind() const;
    const UnitTypeInfo& getTypeInfo() const;

    double getBaseSpeed() const;
    double getCurrentSpeed() const;

    int getEffectiveAttack() const;
    int getEffectiveDefense() const;
    int getMaxHealth() const;

    void restoreHealth(int amount);

    void addTemporaryAttackBonus(int amount, int duration = 3);
    void addTemporaryDefenseBonus(int amount, int duration = 3);
    void addTemporarySpeedMultiplier(double multiplier, int duration = 3);

    std::size_t advanceTurn();
    std::size_t getActiveTemporaryBonusCount() const;

    void clearTemporaryBonuses();

    Health getHealth() const;
    Armor getArmor() const;
    Attack getAttack() const;

    int getX() const;
    int getY() const;

protected:
    void performAttack(Unit& target);
    void applyDamage(int damage);

    void copyTemporaryBonusesTo(Unit& target) const;

    Health health;
    Armor armor;
    Attack attackPower;

private:
    friend class GameField;
    friend class Base;

    void setTerrainModifiers(double speedModifier, int defenseBonus);
    void updatePosition(int newX, int newY);
    Position position;
    GameField* field = nullptr;
    Base* base = nullptr;

    struct TemporaryBonus {
        enum class Type {
            Attack,
            Defense,
            Speed
        };

        Type type;
        int amount;
        double multiplier;
        int turnsRemaining;
        bool justApplied = true;
    };

    const std::size_t id;
    const UnitTypeInfo& typeInfo;

    std::vector<IObserver*> observers;
    const UnitEvent* activeEvent = nullptr;
    std::vector<TemporaryBonus> temporaryBonuses;

    int researchAttackBonus = 0;
    double terrainSpeedModifier;
    int terrainDefenseBonus;
};

std::ostream& operator<<(std::ostream& out, const Unit& object);
