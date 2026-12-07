#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Attributes.h"
#include "Base.h"
#include "GameController.h"
#include "GameFacade.h"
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

    require(controller.damageBase(20), "Base damage request");
    require(!controller.damageBase(20) && base.getHealth() == 500, "One base damage per turn");
    for (int turn = 1; turn <= 4; ++turn) {
        controller.endTurn();
        std::cout << "After turn " << turn << ": infantry attack=" << swordsman->getEffectiveAttack() << std::endl;
        require(swordsman->getEffectiveAttack() == attack + (turn < 4 ? 5 : 0), "Attack bonus duration");
        require(lightArcher->getEffectiveDefense() == defense + (turn < 4 ? 3 : 0), "Defense bonus duration");
        require(cataphract->getCurrentSpeed() == speed * (turn < 4 ? 1.5 : 1.0), "Speed bonus duration");
    }

    require(base.getHealth() == 480 && controller.getCurrentTurn() == 4, "Base damage applied once");
    std::cout << "Base health after turns: " << base.getHealth() << std::endl;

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

char unitSymbol(UnitKind kind) {
    switch (kind) {
        case UnitKind::Swordsman: return 'S';
        case UnitKind::Spearman: return 'P';
        case UnitKind::LightArcher: return 'L';
        case UnitKind::HeavyArcher: return 'H';
        case UnitKind::Cataphract: return 'C';
        case UnitKind::HorseArcher: return 'R';
        case UnitKind::Infantry: return 'I';
        case UnitKind::Archer: return 'A';
        case UnitKind::Mage: return 'M';
        case UnitKind::FlyingUnit: return 'F';
    }
    return '?';
}

void printBoard(const GameField& field, const Base& base) {
    std::cout << "\n    ";
    for (int x = 0; x < field.getWidth(); ++x) std::cout << x << ' ';
    std::cout << "\n  ";
    for (int x = 0; x < field.getWidth() + 2; ++x) std::cout << "X ";
    std::cout << '\n';
    for (int y = 0; y < field.getHeight(); ++y) {
        std::cout << y << " X ";
        for (int x = 0; x < field.getWidth(); ++x) {
            char symbol = field.getTerrain(x, y).getSymbol();
            const NeutralObject* object = field.getNeutralObjectAt(x, y);
            if (const auto* chest = dynamic_cast<const TreasureChest*>(object)) {
                if (!chest->isCollected()) symbol = '$';
            } else if (dynamic_cast<const Trap*>(object)) {
                symbol = '!';
            } else if (dynamic_cast<const Altar*>(object)) {
                symbol = '+';
            } else if (dynamic_cast<const EnergySource*>(object)) {
                symbol = 'E';
            }
            for (const Building& building : field.getBuildings()) {
                if (building.x == x && building.y == y) symbol = '#';
            }
            if (x == base.getX() && y == base.getY()) symbol = 'B';
            if (const Unit* unit = field.getUnit(x, y)) {
                symbol = unitSymbol(unit->getKind());
            }
            std::cout << symbol << ' ';
        }
        std::cout << "X\n";
    }
    std::cout << "  ";
    for (int x = 0; x < field.getWidth() + 2; ++x) std::cout << "X ";
    std::cout << "\n\n";
}

bool runCommand(GameFacade& facade, const std::string& input) {
    const CommandResult result = facade.processInput(input);
    std::cout << (result.success ? "OK: " : "Error: ") << result.message;
    if (result.message.empty() || result.message.back() != '\n') {
        std::cout << '\n';
    }
    return result.success;
}

void showScenarioCommand(GameFacade& facade, const std::string& input) {
    std::cout << "[Command] " << input << '\n';
    require(runCommand(facade, input), "Demo command failed");
}

void printBoardLegend() {
    std::cout << "B - Base, # - Barracks, $ - Chest, ! - Trap, + - Altar, E - Energy\n"
              << ". - Plains, * - Forest, ~ - Swamp, ^ - Mountains\n"
              << "P - Spearman, S - Swordsman, L - LightArcher, H - HeavyArcher\n"
              << "C - Cataphract, R - HorseArcher\n";
}

void showScenarios(GameFacade& facade, const GameField& field, const Base& base) {
    printBoardLegend();
    std::cout << "\n=== Scenario 1: Create units ===\n";
    printBoard(field, base);
    showScenarioCommand(facade, "create unit swordsman at 5,5");
    showScenarioCommand(facade, "create unit spearman at 4,5");
    printBoard(field, base);
    showScenarioCommand(facade, "stats units");
    const Unit* swordsman = field.getUnit(5, 5);
    const Unit* spearman = field.getUnit(4, 5);
    require(swordsman && spearman, "Missing demo units");
    const std::string first = std::to_string(swordsman->getId());
    const std::string second = std::to_string(spearman->getId());

    std::cout << "\n=== Scenario 2: Move, attack and heal ===\n";
    showScenarioCommand(facade, "move unit " + first + " to 5,4");
    showScenarioCommand(facade, "attack unit " + first + " target " + second);
    showScenarioCommand(facade, "heal unit " + first + " target " + second);
    printBoard(field, base);
    showScenarioCommand(facade, "stats units");

    std::cout << "\n=== Scenario 3: Build, research and produce ===\n";
    showScenarioCommand(facade, "build barracks at 3,3");
    showScenarioCommand(facade, "research attack_upgrade");
    require(!field.getBuildings().empty(), "Missing demo barracks");
    showScenarioCommand(facade, "produce swordsman in " +
                        std::to_string(field.getBuildings().front().id));
    printBoard(field, base);
    showScenarioCommand(facade, "stats buildings");
    showScenarioCommand(facade, "stats research");

    std::cout << "\n=== Scenario 4: Collect and distribute resources ===\n";
    showScenarioCommand(facade, "move unit " + first + " to 1,0");
    showScenarioCommand(facade, "collect unit " + first + " from 2");
    showScenarioCommand(facade, "distribute wood to barracks 50");
    showScenarioCommand(facade, "move unit " + first + " to 1,1");
    printBoard(field, base);
    showScenarioCommand(facade, "stats");
    std::cout << "All scenarios completed successfully.\n";
}

void showLoggingScenarios(GameFacade& facade, GameField& field) {
    std::cout << "\n=== Log 1: Console text ===\n";
    showScenarioCommand(facade, "set_logger console");
    showScenarioCommand(facade, "set_format text");
    require(field.setTerrain(0, 5, std::make_unique<Forest>()), "Demo terrain change");
    showScenarioCommand(facade, "create unit swordsman at 5,5");
    showScenarioCommand(facade, "create unit spearman at 4,5");
    const Unit* swordsman = field.getUnit(5, 5);
    const Unit* spearman = field.getUnit(4, 5);
    require(swordsman && spearman, "Missing demo units");
    const auto attacker = std::to_string(swordsman->getId());
    const auto target = std::to_string(spearman->getId());
    showScenarioCommand(facade, "move unit " + attacker + " to 5,4");
    showScenarioCommand(facade, "attack unit " + attacker + " target " + target);
    showScenarioCommand(facade, "heal unit " + attacker + " target " + target);

    std::cout << "\n=== Log 2: JSON file ===\n";
    showScenarioCommand(facade, "set_logger file game_log.json");
    showScenarioCommand(facade, "set_format json");
    showScenarioCommand(facade, "build barracks at 3,3");
    showScenarioCommand(facade, "research attack_upgrade");

    std::cout << "\n=== Log 3: Disable and enable ===\n";
    showScenarioCommand(facade, "set_logger null");
    showScenarioCommand(facade, "create unit lightarcher at 5,3");
    showScenarioCommand(facade, "set_logger console");
    showScenarioCommand(facade, "stats units");

    std::cout << "\n=== Log 4: Switch CSV to text ===\n";
    require(field.setNeutralObjectAt(3, 0, std::make_unique<TreasureChest>(30)),
            "Missing second demo chest");
    showScenarioCommand(facade, "set_format csv");
    showScenarioCommand(facade, "move unit " + attacker + " to 1,0");
    showScenarioCommand(facade, "collect unit " + attacker + " from 2");
    showScenarioCommand(facade, "set_format text");
    showScenarioCommand(facade, "move unit " + attacker + " to 3,0");
    showScenarioCommand(facade, "collect unit " + attacker + " from 4");
    std::cout << "All logging scenarios completed successfully.\n";
}

void runGame(const std::string& mode) {
    Base base(0, 0, 500, 10, 5);
    GameField field(6, 6, 10);
    GameFacade facade(base, field);
    base.addResources({300, 100, 100, 1000});

    require(field.setTerrain(1, 1, std::make_unique<Forest>()), "Forest");
    require(field.setTerrain(2, 0, std::make_unique<Swamp>()), "Swamp");
    require(field.setTerrain(5, 0, std::make_unique<Mountains>()), "Mountains");
    require(field.setNeutralObjectAt(1, 0, std::make_unique<TreasureChest>(50)), "Chest");
    require(field.setNeutralObjectAt(2, 1, std::make_unique<Trap>(20)), "Trap");
    require(field.setNeutralObjectAt(4, 2, std::make_unique<Altar>()), "Altar");
    require(field.setNeutralObjectAt(2, 2, std::make_unique<EnergySource>()), "EnergySource");

    if (mode == "--log-demo") {
        showLoggingScenarios(facade, field);
        return;
    }
    if (mode.empty()) {
        showScenarios(facade, field, base);
        return;
    }

    std::cout << "Game started. Field: 6x6, base: (0,0).\n"
              << "Type help for commands or exit to quit.\n";
    printBoardLegend();
    printBoard(field, base);
    std::string input;
    while (std::cout << "> " && std::getline(std::cin, input)) {
        const auto first = input.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            continue;
        }
        const auto last = input.find_last_not_of(" \t\r\n");
        std::cout << "[Command] " << input << '\n';
        if (input.compare(first, last - first + 1, "exit") == 0) {
            runCommand(facade, input);
            break;
        }
        std::string action;
        std::istringstream(input) >> action;
        if (runCommand(facade, input) && action != "stats" && action != "help" &&
            action != "set_logger" && action != "set_format") {
            printBoard(field, base);
        }
    }
}

int main(int argc, char* argv[]) {
    const std::string mode = argc > 1 ? argv[1] : "";
    if (argc > 2 || (argc == 2 && mode != "--demo" && mode != "--interactive" &&
                     mode != "--log-demo")) {
        std::cerr << "Usage: game [--demo|--interactive|--log-demo]\n";
        return 1;
    }
    try {
        if (mode == "--demo") {
            scenario1();
            scenario2();
            scenario3();
            scenario4();
            scenario5();
            scenario6();
            std::cout << "All scenarios completed successfully." << std::endl;
        } else {
            runGame(mode);
        }
    }
    catch (const std::exception& error) {
        std::cerr << "Scenario failed: " << error.what() << std::endl;
        return 1;
    }
    return 0;
}
