#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "Attributes.h"
#include "Base.h"
#include "GameController.h"
#include "GameField.h"
#include "NeutralObjects.h"
#include "Terrain.h"
#include "TerrainMap.h"
#include "TerrainProxy.h"
#include "UnitEvent.h"
#include "UnitFactory.h"
#include "UnitKind.h"

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void scenario1() {
    std::cout << "=== Scenario 1: Create and populate field ===" << std::endl;

    GameField field(5, 5, 10);
    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;
    CavalryFactory cavalryFactory;

    field.addUnit(infantryFactory, UnitKind::Swordsman, 1, 1);
    field.addUnit(infantryFactory, UnitKind::Spearman, 2, 1);
    field.addUnit(archerFactory, UnitKind::LightArcher, 3, 2);
    field.addUnit(archerFactory, UnitKind::HeavyArcher, 4, 2);
    field.addUnit(cavalryFactory, UnitKind::Cataphract, 0, 4);
    field.addUnit(cavalryFactory, UnitKind::HorseArcher, 1, 4);

    std::cout << "Field size: " << field.size() << std::endl;
    std::cout << "Field dimensions: " << field.getWidth() << "x" << field.getHeight() << std::endl;
    std::cout << "Max units: " << field.getMaxUnits() << std::endl;
    std::cout << "Units:" << std::endl;

    for (const Unit& unit : field) {
        std::cout << "  " << unit.getType()
                  << " at (" << unit.getX() << "," << unit.getY()
                  << ") hp=" << unit.getHealth().getValue()
                  << " armor=" << unit.getArmor().getValue()
                  << " attack=" << unit.getAttack().getValue()
                  << std::endl;
    }

    std::cout << "Centralized move:" << std::endl;
    std::cout << "  move (1,1)->(0,0): " << field.moveUnit(1, 1, 0, 0) << std::endl;
    std::cout << "  unit at (0,0): " << field.getUnit(0, 0)->getType() << std::endl;
    std::cout << "  cell (1,1) empty: " << (field.getUnit(1, 1) == nullptr) << std::endl;
    std::cout << "  moved unit coords: " << field.getUnit(0, 0)->getX()
              << "," << field.getUnit(0, 0)->getY() << std::endl;

    const GameField& readonly = field;

    std::cout << "Const traversal:" << std::endl;

    for (const Unit& unit : readonly) {
        std::cout << "  " << unit.getType() << std::endl;
    }

    std::cout << std::endl;
}

void scenario2() {
    std::cout << "=== Scenario 2: Deep copy ===" << std::endl;

    GameField original(5, 5, 10);
    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;

    original.addUnit(infantryFactory, UnitKind::Swordsman, 1, 1);
    original.addUnit(archerFactory, UnitKind::LightArcher, 3, 2);

    GameField copy = original;

    std::cout << "Copy constructor test:" << std::endl;
    std::cout << "  Original size: " << original.size() << std::endl;
    std::cout << "  Copy size: " << copy.size() << std::endl;

    original.damageUnit(1, 1, 50);

    std::cout << "  After damage to original:" << std::endl;
    std::cout << "    Original hp at (1,1): "
              << original.getUnit(1, 1)->getHealth().getValue() << std::endl;
    std::cout << "    Copy hp at (1,1): "
              << copy.getUnit(1, 1)->getHealth().getValue() << std::endl;

    require(copy.moveUnit(3, 2, 4, 3), "Copy movement");
    require(original.getUnit(3, 2) && !original.getUnit(4, 3), "Copy position independence");
    require(copy.moveUnit(4, 3, 3, 2), "Copy return movement");
    original.removeUnit(3, 2);

    std::cout << "  After remove from original:" << std::endl;
    std::cout << "    Original size: " << original.size() << std::endl;
    std::cout << "    Copy size: " << copy.size() << std::endl;
    std::cout << "    Copy still has unit at (3,2): "
              << (copy.getUnit(3, 2) != nullptr) << std::endl;

    GameField assigned(3, 3, 5);
    assigned.addUnit(infantryFactory, UnitKind::Spearman, 0, 0);

    std::cout << "Copy assignment test:" << std::endl;
    std::cout << "  Assigned size before: " << assigned.size() << std::endl;
    std::cout << "  Assigned unit type: " << assigned.getUnit(0, 0)->getType() << std::endl;

    assigned = original;

    std::cout << "  After assignment:" << std::endl;
    std::cout << "    Assigned size: " << assigned.size() << std::endl;
    std::cout << "    Assigned has Swordsman at (1,1): "
              << (assigned.getUnit(1, 1) != nullptr) << std::endl;
    std::cout << "    Assigned has Spearman at (0,0): "
              << (assigned.getUnit(0, 0) != nullptr) << std::endl;
    std::cout << "    Original size unchanged: " << original.size() << std::endl;

    std::cout << "  Independence check:" << std::endl;

    assigned.damageUnit(1, 1, 10);

    std::cout << "    Assigned hp at (1,1) after damage: "
              << assigned.getUnit(1, 1)->getHealth().getValue() << std::endl;
    std::cout << "    Original hp at (1,1) unchanged: "
              << original.getUnit(1, 1)->getHealth().getValue() << std::endl;

    std::cout << std::endl;
}

void scenario3() {
    std::cout << "=== Scenario 3: Move semantics ===" << std::endl;

    GameField source(5, 5, 10);
    InfantryFactory infantryFactory;

    source.addUnit(infantryFactory, UnitKind::Swordsman, 1, 1);
    source.addUnit(infantryFactory, UnitKind::Spearman, 2, 2);

    std::cout << "Move constructor test:" << std::endl;
    std::cout << "  Source size before move: " << source.size() << std::endl;

    GameField moved = std::move(source);

    std::cout << "  Source size after move: " << source.size() << std::endl;
    std::cout << "  Moved size: " << moved.size() << std::endl;

    GameField target(3, 3, 5);
    InfantryFactory factory2;

    target.addUnit(factory2, UnitKind::Swordsman, 0, 0);

    std::cout << "Move assignment test:" << std::endl;
    std::cout << "  Target size before move assignment: " << target.size() << std::endl;

    target = std::move(moved);

    std::cout << "  Target size after move assignment: " << target.size() << std::endl;
    std::cout << "  Moved size after assignment: " << moved.size() << std::endl;

    std::cout << std::endl;
}

void scenario4() {
    std::cout << "=== Scenario 4: Iterator with mass action ===" << std::endl;

    GameField field(5, 5, 10);
    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;

    field.addUnit(infantryFactory, UnitKind::Swordsman, 1, 1);
    field.addUnit(infantryFactory, UnitKind::Spearman, 2, 2);
    field.addUnit(archerFactory, UnitKind::LightArcher, 3, 3);

    std::cout << "Before mass damage:" << std::endl;

    for (const Unit& unit : field) {
        std::cout << "  " << unit.getType()
                  << " hp=" << unit.getHealth().getValue() << std::endl;
    }

    std::cout << "Applying 20 damage to all units..." << std::endl;

    for (Unit& unit : field) {
        unit.takeDamage(20);
    }

    std::cout << "After mass damage:" << std::endl;

    for (const Unit& unit : field) {
        std::cout << "  " << unit.getType()
                  << " hp=" << unit.getHealth().getValue() << std::endl;
    }

    std::cout << std::endl;
}

void scenario5() {
    std::cout << "=== Scenario 5: Deferred removal during iteration ===" << std::endl;

    GameField field(5, 5, 10);
    InfantryFactory infantryFactory;

    field.addUnit(infantryFactory, UnitKind::Swordsman, 1, 1);
    field.addUnit(infantryFactory, UnitKind::Spearman, 2, 2);
    field.addUnit(infantryFactory, UnitKind::Swordsman, 3, 3);

    std::cout << "Before removal:" << std::endl;

    for (const Unit& unit : field) {
        std::cout << "  " << unit.getType()
                  << " at (" << unit.getX() << "," << unit.getY() << ")"
                  << std::endl;
    }

    std::vector<std::pair<int, int>> doomed;

    for (const Unit& unit : field) {
        if (unit.getHealth().getValue() < 100) {
            doomed.push_back(std::make_pair(unit.getX(), unit.getY()));
        }
    }

    std::cout << "Removing units with health < 100..." << std::endl;

    for (const std::pair<int, int>& position : doomed) {
        field.removeUnit(position.first, position.second);
    }

    std::cout << "After removal:" << std::endl;

    for (const Unit& unit : field) {
        std::cout << "  " << unit.getType()
                  << " at (" << unit.getX() << "," << unit.getY() << ")"
                  << std::endl;
    }

    std::cout << std::endl;
}

const char* getEventName(UnitEventType type) {
    switch (type) {
    case UnitEventType::Created:
        return "Created";
    case UnitEventType::Damaged:
        return "Damaged";
    case UnitEventType::Destroyed:
        return "Destroyed";
    default:
        return "Unknown";
    }
}

void scenario6() {
    std::cout << "=== Scenario 6: Integrated game loop ===" << std::endl;

    Base base(0, 0, 500, 8, 0);
    GameField field(6, 4, 8);
    GameController controller(base, field);

    // настройка карты
    require(field.setTerrain(1, 1, std::make_unique<Forest>()), "Forest");
    require(field.setTerrain(1, 2, std::make_unique<Forest>()), "Forest");
    require(field.setTerrain(2, 0, std::make_unique<Swamp>()), "Swamp");
    require(field.setTerrain(5, 0, std::make_unique<Mountains>()), "Mountains");
    require(field.setTerrain(5, 1, std::make_unique<Mountains>()), "Mountains");
    require(field.setNeutralObjectAt(5, 0, std::make_unique<TreasureChest>(50)), "Chest");
    require(field.setNeutralObjectAt(1, 1, std::make_unique<Trap>(20)), "Trap");
    require(field.setNeutralObjectAt(4, 2, std::make_unique<Altar>()), "Altar");
    require(field.setNeutralObjectAt(2, 0, std::make_unique<EnergySource>()), "EnergySource");

    auto swordsman = controller.createUnit(UnitKind::Swordsman, 0, 1);
    auto heavyArcher = controller.createUnit(UnitKind::HeavyArcher, 0, 2);
    auto cataphract = controller.createUnit(UnitKind::Cataphract, 3, 0);
    auto lightArcher = controller.createUnit(UnitKind::LightArcher, 3, 2);
    auto flyingUnit = controller.createUnit(UnitKind::FlyingUnit, 5, 0);
    auto mage = controller.createUnit(UnitKind::Mage, 4, 1);
    auto spearman = controller.createUnit(UnitKind::Spearman, 0, 3);
    auto horseArcher = controller.createUnit(UnitKind::HorseArcher, 3, 3);
    require(swordsman && heavyArcher && cataphract && lightArcher &&
            flyingUnit && mage && spearman && horseArcher, "Failed to create all units");
    require(base.getUnitCount() == 8 && field.size() == 8, "Initial unit count");
    require(!controller.createUnit(UnitKind::Swordsman, 2, 3), "Unit limit");
    std::cout << "Base and field units: " << base.getUnitCount() << std::endl;

    // проверка ландшафта
    require(field.getTerrain(4, 1).getSpeedModifier(UnitKind::Mage) == 1.0, "Plains speed");
    require(controller.moveUnit(0, 1, 1, 1), "Swordsman move to Forest");
    const double forestSpeed = swordsman->getCurrentSpeed();
    TerrainProxy forest = field.getTerrain(1, 1);
    require(forest.getSpeedModifier(UnitKind::Swordsman) == 0.7, "Forest modifier");
    require(forest.getSpeedModifier(UnitKind::Swordsman) == 0.7 &&
            swordsman->getCurrentSpeed() == forestSpeed, "Repeated terrain reads");
    require(!controller.moveUnit(0, 2, 1, 2), "HeavyArcher must not enter Forest");
    require(heavyArcher->getX() == 0 && heavyArcher->getY() == 2, "Rejected move changed position");
    require(!controller.moveUnit(4, 1, 5, 1), "Mage must not enter Mountains");
    require(mage->getX() == 4 && mage->getY() == 1, "Rejected mage move changed position");
    require(controller.moveUnit(5, 0, 5, 1), "FlyingUnit move in Mountains");
    require(controller.moveUnit(5, 1, 5, 0), "FlyingUnit return to chest");
    std::cout << "HeavyArcher and Mage stayed in place" << std::endl;

    const int hpBeforeTrap = swordsman->getHealth().getValue();
    require(controller.interactWithNeutralObject(1, 1), "Trap interaction");
    require(swordsman->getHealth().getValue() == hpBeforeTrap - (20 - swordsman->getEffectiveDefense()), "Trap damage");
    std::cout << "Swordsman health after Trap: " << swordsman->getHealth().getValue() << std::endl;
    require(controller.moveUnit(3, 0, 2, 0), "Cataphract move to Swamp");
    require(controller.damageUnit(2, 0, 20), "Cataphract damage");
    require(cataphract->getHealth().getValue() < cataphract->getMaxHealth(), "Damage before healing");
    require(controller.interactWithNeutralObject(2, 0), "EnergySource interaction");
    require(cataphract->getHealth().getValue() == cataphract->getMaxHealth(), "Healing");
    std::cout << "Cataphract health after EnergySource: " << cataphract->getHealth().getValue() << std::endl;

    // один алтарь для трёх категорий юнитов
    require(controller.moveUnit(3, 2, 4, 2), "Archer move to Altar");
    const int defense = lightArcher->getEffectiveDefense();
    require(controller.interactWithNeutralObject(4, 2), "Archer Altar");
    require(lightArcher->getEffectiveDefense() == defense + 3, "Archer bonus");
    std::cout << "Archer defense: " << defense << " -> " << lightArcher->getEffectiveDefense() << std::endl;
    require(controller.moveUnit(4, 2, 3, 2), "Archer leaves Altar");
    require(controller.moveUnit(2, 0, 4, 2), "Cavalry move to Altar");
    const double speed = cataphract->getCurrentSpeed();
    require(controller.interactWithNeutralObject(4, 2), "Cavalry Altar");
    require(cataphract->getCurrentSpeed() == speed * 1.5, "Cavalry bonus");
    std::cout << "Cavalry speed: " << speed << " -> " << cataphract->getCurrentSpeed() << std::endl;
    require(controller.moveUnit(4, 2, 3, 0), "Cavalry leaves Altar");
    require(controller.moveUnit(1, 1, 4, 2), "Infantry move to Altar");
    const int attack = swordsman->getEffectiveAttack();
    require(controller.interactWithNeutralObject(4, 2), "Infantry Altar");
    require(swordsman->getEffectiveAttack() == attack + 5, "Infantry bonus");
    require(controller.interactWithNeutralObject(4, 2), "Repeat Altar");
    require(swordsman->getEffectiveAttack() == attack + 5, "Bonus must not accumulate");
    std::cout << "Infantry attack: " << attack << " -> " << swordsman->getEffectiveAttack() << std::endl;
    require(controller.interactWithNeutralObject(5, 0), "Chest interaction");
    require(!controller.interactWithNeutralObject(5, 0) && base.getResources().gold == 50, "Chest used twice");
    std::cout << "Base gold: " << base.getResources().gold << std::endl;

    // бой двух юнитов и освобождение места в базе
    const int damage = swordsman->getEffectiveAttack() - mage->getEffectiveDefense();
    const int mageHp = mage->getHealth().getValue();
    swordsman->attack(*mage);
    require(damage > 0 && mage->getHealth().getValue() == mageHp - damage, "Unit attack damage");
    std::cout << "Swordsman attacks Mage: " << mageHp << " -> " << mage->getHealth().getValue() << " HP" << std::endl;
    for (int i = 0; i < 10 && !mage->getHealth().isZero(); ++i) {
        swordsman->attack(*mage);
    }
    require(mage->getHealth().isZero() && !field.getUnit(4, 1), "Dead unit cell");
    require(base.getUnitCount() == 7 && field.size() == 7 && base.getDestroyedUnitCount() == 1, "Death accounting");
    require(!mage->getBase(), "Observer detach");
    require(!controller.damageUnit(4, 1, 1000), "Damage to empty cell");
    mage->takeDamage(1000);
    require(base.getDestroyedUnitCount() == 1, "Repeated death");
    std::cout << "After death: base=" << base.getUnitCount() << ", field=" << field.size() << std::endl;
    require(controller.createUnit(UnitKind::Mage, 4, 1) != nullptr, "Replacement after death");
    require(base.getUnitCount() == 8 && field.size() == 8, "Replacement count");

    for (int turn = 1; turn <= 3; ++turn) {
        controller.endTurn();
        std::cout << "After turn " << turn << ": infantry attack=" << swordsman->getEffectiveAttack() << std::endl;
        require(swordsman->getEffectiveAttack() == attack + (turn < 3 ? 5 : 0), "Attack bonus duration");
        require(lightArcher->getEffectiveDefense() == defense + (turn < 3 ? 3 : 0), "Defense bonus duration");
        require(cataphract->getCurrentSpeed() == speed * (turn < 3 ? 1.5 : 1.0), "Speed bonus duration");
    }

    std::cout << "=== Observer event log ===" << std::endl;
    int created = 0;
    int destroyed = 0;
    for (const UnitEvent& event : base.getEventLog()) {
        std::cout << getEventName(event.type) << " | Unit ID: " << event.unitId
                  << " | Damage: " << event.damage << std::endl;
        if (event.type == UnitEventType::Created) ++created;
        if (event.type == UnitEventType::Destroyed) ++destroyed;
    }
    require(created == 9 && destroyed == 1, "Observer event count");
    std::cout << "Total events: " << base.getEventLog().size() << std::endl;
}

int main() {
    try {
        scenario1();
        scenario2();
        scenario3();
        scenario4();
        scenario5();
        scenario6();
    }
    catch (const std::exception& error) {
        std::cerr << "Scenario failed: " << error.what() << std::endl;
        return 1;
    }
    std::cout << "All scenarios completed successfully." << std::endl;
    return 0;
}
