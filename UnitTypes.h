#pragma once

#include <string>

#include "Unit.h"
#include "UnitKind.h"

class Infantry : public Unit {
public:
    Infantry(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

    void attack(Unit& target) override;
    void takeDamage(int damage) override;

protected:
    Infantry(UnitKind kind, const Health& health, const Armor& armor,
             const Attack& attack, int x, int y);
};

class Swordsman : public Infantry {
public:
    Swordsman(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    Swordsman(const Health& health, const Armor& armor,
              const Attack& attack, int x, int y);
};

class Spearman : public Infantry {
public:
    Spearman(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    Spearman(const Health& health, const Armor& armor,
             const Attack& attack, int x, int y);
};

class Archer : public Unit {
public:
    Archer(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

    void attack(Unit& target) override;
    void takeDamage(int damage) override;

protected:
    Archer(UnitKind kind, const Health& health, const Armor& armor,
           const Attack& attack, int x, int y);
};

class LightArcher : public Archer {
public:
    LightArcher(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    LightArcher(const Health& health, const Armor& armor,
                const Attack& attack, int x, int y);
};

class HeavyArcher : public Archer {
public:
    HeavyArcher(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    HeavyArcher(const Health& health, const Armor& armor,
                const Attack& attack, int x, int y);
};

class Cavalry : public Unit {
protected:
    Cavalry(UnitKind kind, const Health& health, const Armor& armor,
            const Attack& attack, int x, int y);

public:
    void attack(Unit& target) override;
    void takeDamage(int damage) override;
};

class Cataphract : public Cavalry {
public:
    Cataphract(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    Cataphract(const Health& health, const Armor& armor,
               const Attack& attack, int x, int y);
};

class HorseArcher : public Cavalry {
public:
    HorseArcher(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

private:
    HorseArcher(const Health& health, const Armor& armor,
                const Attack& attack, int x, int y);
};

class Mage : public Unit {
public:
    Mage(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

    void attack(Unit& target) override;
    void takeDamage(int damage) override;

private:
    Mage(const Health& health, const Armor& armor,
         const Attack& attack, int x, int y);
};

class FlyingUnit : public Unit {
public:
    FlyingUnit(int x, int y);

    Unit* clone() const override;
    std::string getType() const override;

    void attack(Unit& target) override;
    void takeDamage(int damage) override;

private:
    FlyingUnit(const Health& health, const Armor& armor,
               const Attack& attack, int x, int y);
};