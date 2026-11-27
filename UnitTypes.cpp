#include "UnitTypes.h"

#include <memory>

// Infantry

Infantry::Infantry(int x, int y)
    : Infantry(UnitKind::Infantry,
               Health(UnitTypeInfo::getInfo(UnitKind::Infantry).maxHealth),
               Armor(4),
               Attack(UnitTypeInfo::getInfo(UnitKind::Infantry).baseAttack),
               x, y) {}

Infantry::Infantry(UnitKind kind, const Health& health, const Armor& armor,
                   const Attack& attack, int x, int y)
    : Unit(kind, health, armor, attack, x, y) {}

Unit* Infantry::clone() const {
    std::unique_ptr<Infantry> copy(new Infantry(
        UnitKind::Infantry, health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Infantry::getType() const {
    return "Infantry";
}


void Infantry::attack(Unit& target) {
    performAttack(target);
}

void Infantry::takeDamage(int damage) {
    applyDamage(damage);
}

// Swordsman

Swordsman::Swordsman(int x, int y)
    : Infantry(UnitKind::Swordsman,
               Health(UnitTypeInfo::getInfo(UnitKind::Swordsman).maxHealth),
               Armor(5),
               Attack(UnitTypeInfo::getInfo(UnitKind::Swordsman).baseAttack),
               x, y) {}

Swordsman::Swordsman(const Health& health, const Armor& armor,
                     const Attack& attack, int x, int y)
    : Infantry(UnitKind::Swordsman, health, armor, attack, x, y) {}

Unit* Swordsman::clone() const {
    std::unique_ptr<Swordsman> copy(new Swordsman(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Swordsman::getType() const {
    return "Swordsman";
}

// Spearman

Spearman::Spearman(int x, int y)
    : Infantry(UnitKind::Spearman,
               Health(UnitTypeInfo::getInfo(UnitKind::Spearman).maxHealth),
               Armor(4),
               Attack(UnitTypeInfo::getInfo(UnitKind::Spearman).baseAttack),
               x, y) {}

Spearman::Spearman(const Health& health, const Armor& armor,
                   const Attack& attack, int x, int y)
    : Infantry(UnitKind::Spearman, health, armor, attack, x, y) {}

Unit* Spearman::clone() const {
    std::unique_ptr<Spearman> copy(new Spearman(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Spearman::getType() const {
    return "Spearman";
}

// Archer

Archer::Archer(int x, int y)
    : Archer(UnitKind::Archer,
             Health(UnitTypeInfo::getInfo(UnitKind::Archer).maxHealth),
             Armor(2),
             Attack(UnitTypeInfo::getInfo(UnitKind::Archer).baseAttack),
             x, y) {}

Archer::Archer(UnitKind kind, const Health& health, const Armor& armor,
               const Attack& attack, int x, int y)
    : Unit(kind, health, armor, attack, x, y) {}

Unit* Archer::clone() const {
    std::unique_ptr<Archer> copy(new Archer(
        UnitKind::Archer, health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Archer::getType() const {
    return "Archer";
}


void Archer::attack(Unit& target) {
    performAttack(target);
}

void Archer::takeDamage(int damage) {
    applyDamage(damage);
}

// LightArcher

LightArcher::LightArcher(int x, int y)
    : Archer(UnitKind::LightArcher,
             Health(UnitTypeInfo::getInfo(UnitKind::LightArcher).maxHealth),
             Armor(1),
             Attack(UnitTypeInfo::getInfo(UnitKind::LightArcher).baseAttack),
             x, y) {}

LightArcher::LightArcher(const Health& health, const Armor& armor,
                         const Attack& attack, int x, int y)
    : Archer(UnitKind::LightArcher, health, armor, attack, x, y) {}

Unit* LightArcher::clone() const {
    std::unique_ptr<LightArcher> copy(new LightArcher(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string LightArcher::getType() const {
    return "LightArcher";
}

// HeavyArcher

HeavyArcher::HeavyArcher(int x, int y)
    : Archer(UnitKind::HeavyArcher,
             Health(UnitTypeInfo::getInfo(UnitKind::HeavyArcher).maxHealth),
             Armor(3),
             Attack(UnitTypeInfo::getInfo(UnitKind::HeavyArcher).baseAttack),
             x, y) {}

HeavyArcher::HeavyArcher(const Health& health, const Armor& armor,
                         const Attack& attack, int x, int y)
    : Archer(UnitKind::HeavyArcher, health, armor, attack, x, y) {}

Unit* HeavyArcher::clone() const {
    std::unique_ptr<HeavyArcher> copy(new HeavyArcher(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string HeavyArcher::getType() const {
    return "HeavyArcher";
}

// Cavalry

Cavalry::Cavalry(UnitKind kind, const Health& health, const Armor& armor,
                 const Attack& attack, int x, int y)
    : Unit(kind, health, armor, attack, x, y) {}


void Cavalry::attack(Unit& target) {
    performAttack(target);
}

void Cavalry::takeDamage(int damage) {
    applyDamage(damage);
}

// Cataphract

Cataphract::Cataphract(int x, int y)
    : Cavalry(UnitKind::Cataphract,
              Health(UnitTypeInfo::getInfo(UnitKind::Cataphract).maxHealth),
              Armor(8),
              Attack(UnitTypeInfo::getInfo(UnitKind::Cataphract).baseAttack),
              x, y) {}

Cataphract::Cataphract(const Health& health, const Armor& armor,
                       const Attack& attack, int x, int y)
    : Cavalry(UnitKind::Cataphract, health, armor, attack, x, y) {}

Unit* Cataphract::clone() const {
    std::unique_ptr<Cataphract> copy(new Cataphract(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Cataphract::getType() const {
    return "Cataphract";
}

// HorseArcher

HorseArcher::HorseArcher(int x, int y)
    : Cavalry(UnitKind::HorseArcher,
              Health(UnitTypeInfo::getInfo(UnitKind::HorseArcher).maxHealth),
              Armor(2),
              Attack(UnitTypeInfo::getInfo(UnitKind::HorseArcher).baseAttack),
              x, y) {}

HorseArcher::HorseArcher(const Health& health, const Armor& armor,
                         const Attack& attack, int x, int y)
    : Cavalry(UnitKind::HorseArcher, health, armor, attack, x, y) {}

Unit* HorseArcher::clone() const {
    std::unique_ptr<HorseArcher> copy(new HorseArcher(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string HorseArcher::getType() const {
    return "HorseArcher";
}

// Mage

Mage::Mage(int x, int y)
    : Mage(Health(UnitTypeInfo::getInfo(UnitKind::Mage).maxHealth),
           Armor(1),
           Attack(UnitTypeInfo::getInfo(UnitKind::Mage).baseAttack),
           x, y) {}

Mage::Mage(const Health& health, const Armor& armor,
           const Attack& attack, int x, int y)
    : Unit(UnitKind::Mage, health, armor, attack, x, y) {}

Unit* Mage::clone() const {
    std::unique_ptr<Mage> copy(new Mage(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string Mage::getType() const {
    return "Mage";
}


void Mage::attack(Unit& target) {
    performAttack(target);
}

void Mage::takeDamage(int damage) {
    applyDamage(damage);
}

// FlyingUnit

FlyingUnit::FlyingUnit(int x, int y)
    : FlyingUnit(Health(UnitTypeInfo::getInfo(UnitKind::FlyingUnit).maxHealth),
                 Armor(3),
                 Attack(UnitTypeInfo::getInfo(UnitKind::FlyingUnit).baseAttack),
                 x, y) {}

FlyingUnit::FlyingUnit(const Health& health, const Armor& armor,
                       const Attack& attack, int x, int y)
    : Unit(UnitKind::FlyingUnit, health, armor, attack, x, y) {}

Unit* FlyingUnit::clone() const {
    std::unique_ptr<FlyingUnit> copy(new FlyingUnit(
        health, armor, attackPower, getX(), getY()
    ));

    copyTemporaryBonusesTo(*copy);
    return copy.release();
}

std::string FlyingUnit::getType() const {
    return "FlyingUnit";
}


void FlyingUnit::attack(Unit& target) {
    performAttack(target);
}

void FlyingUnit::takeDamage(int damage) {
    applyDamage(damage);
}