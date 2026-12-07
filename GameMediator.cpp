#include "GameMediator.h"
#include "GameLog.h"
#include <limits>
#include <sstream>
#include <stdexcept>
#include "NeutralObjects.h"

GameMediator::GameMediator(Base& base, GameField& field)
    : base(base), field(field), controller(base, field) {}

std::shared_ptr<Unit> GameMediator::findOwnedUnit(std::size_t id) {
    const Unit* unit = field.getUnitById(id);
    if (!unit || unit->getBase() != &base || unit->getHealth().isZero()) {
        return nullptr;
    }
    return field.getSharedUnit(unit->getX(), unit->getY());
}

CommandResult GameMediator::createUnit(UnitKind type, int x, int y) {
    int price;
    try {
        price = UnitTypeInfo::getInfo(type).cost;
    }
    catch (const std::invalid_argument&) {
        return {false, "Unknown unit type"};
    }
    const Resources cost{0, 0, 0, price};
    if (!base.canCreateUnit() || field.size() >= field.getMaxUnits()) {
        return {false, "Unit limit reached or base destroyed"};
    }
    if (!base.canSpendResources(cost)) {
        return {false, "Not enough gold"};
    }
    if (!field.insideBounds(x, y) || field.isBaseCell(x, y) ||
        field.isBuildingCell(x, y) || field.getUnit(x, y)) {
        return {false, "Invalid unit position"};
    }
    std::shared_ptr<Unit> unit;
    try {
        unit = controller.createUnit(type, x, y);
    }
    catch (const std::overflow_error&) {
        return {false, "Terrain modifiers exceed unit limits"};
    }
    catch (const std::logic_error&) {
        return {false, "Invalid terrain modifiers"};
    }
    if (!unit) {
        return {false, "Cannot create unit at this position"};
    }
    base.spendResources(cost);
    return {true, "Unit created, ID: " + std::to_string(unit->getId())};
}

CommandResult GameMediator::moveUnit(std::size_t unitId, int x, int y) {
    auto unit = findOwnedUnit(unitId);
    if (!unit || base.isDestroyed()) {
        return {false, "Unit unavailable"};
    }
    try {
        if (!controller.moveUnit(unit->getX(), unit->getY(), x, y)) {
            return {false, "Cannot move unit to this position"};
        }
    }
    catch (const std::overflow_error&) {
        return {false, "Terrain modifiers exceed unit limits"};
    }
    catch (const std::logic_error&) {
        return {false, "Invalid terrain modifiers"};
    }
    return {true, "Unit moved"};
}

CommandResult GameMediator::attack(std::size_t unitId, std::size_t targetId) {
    auto unit = findOwnedUnit(unitId);
    const Unit* found = field.getUnitById(targetId);
    if (!unit || !found || unitId == targetId ||
        found->getHealth().isZero() || base.isDestroyed()) {
        return {false, "Invalid attacker or target"};
    }
    auto target = field.getSharedUnit(found->getX(), found->getY());
    const int previousHealth = target->getHealth().getValue();
    unit->attack(*target);
    const int damage = previousHealth - target->getHealth().getValue();
    return {true, "Damage: " + std::to_string(damage) +
                  ", target HP: " + std::to_string(target->getHealth().getValue())};
}

CommandResult GameMediator::buildBuilding(const std::string& type, int x, int y) {
    const Resources cost{100, 0, 0, 0};
    if (type != "barracks") {
        return {false, "Unknown building type"};
    }
    if (base.isDestroyed()) {
        return {false, "Base is destroyed"};
    }
    if (!field.getBuildings().empty()) {
        return {false, "Barracks already built"};
    }
    if (!base.canSpendResources(cost)) {
        return {false, "Not enough wood"};
    }
    if (!field.addBuilding(type, x, y)) {
        return {false, "Invalid building position"};
    }
    base.spendResources(cost);
    const auto id = field.getBuildings().back().id;
    recordGameLog(field.logger_, "INFO", "BASE", "Built ", type, " #", id,
                  " at (", x, ',', y, ") from ", base);
    return {true, "Barracks built, ID: " + std::to_string(id)};
}

CommandResult GameMediator::research(const std::string& name) {
    if (name != "attack_upgrade") {
        return {false, "Unknown research"};
    }
    if (!base.researchAttack()) {
        return {false, "Research unavailable or already completed"};
    }
    return {true, "Attack upgrade completed"};
}

CommandResult GameMediator::distributeResources(const std::string& resource,
                                                const std::string& building, int amount) {
    if (base.isDestroyed() || amount <= 0) {
        return {false, "Invalid resource distribution"};
    }
    for (Building& target : field.buildings) {
        if (target.type != building) {
            continue;
        }
        Resources cost;
        int* allocated = nullptr;
        if (resource == "wood") {
            cost.wood = amount;
            allocated = &target.allocated.wood;
        } else if (resource == "metal") {
            cost.metal = amount;
            allocated = &target.allocated.metal;
        } else if (resource == "energy") {
            cost.energy = amount;
            allocated = &target.allocated.energy;
        } else if (resource == "gold") {
            cost.gold = amount;
            allocated = &target.allocated.gold;
        } else {
            return {false, "Unknown resource"};
        }
        if (!base.canSpendResources(cost) ||
            amount > std::numeric_limits<int>::max() - *allocated) {
            return {false, "Not enough resources or allocation limit reached"};
        }
        base.spendResources(cost);
        *allocated += amount;
        return {true, "Resources allocated to " + building};
    }
    return {false, "Building not found"};
}

CommandResult GameMediator::produceUnit(UnitKind type, std::size_t buildingId) {
    const Building* building = field.getBuilding(buildingId);
    if (!building || building->type != "barracks") {
        return {false, "Barracks not found"};
    }
    int price;
    try {
        price = UnitTypeInfo::getInfo(type).cost;
    }
    catch (const std::invalid_argument&) {
        return {false, "Unknown unit type"};
    }
    const Resources cost{0, 0, 0, price};
    if (!base.canCreateUnit() || field.size() >= field.getMaxUnits() ||
        !base.canSpendResources(cost)) {
        return {false, "Unit limit reached or not enough gold"};
    }
    const int offsets[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (const auto& offset : offsets) {
        const int x = building->x + offset[0];
        const int y = building->y + offset[1];
        if (!field.insideBounds(x, y) || field.isBaseCell(x, y) ||
            field.isBuildingCell(x, y) || field.getUnit(x, y)) {
            continue;
        }
        // Используем тот же путь создания и списания ресурсов
        auto result = createUnit(type, x, y);
        if (result.success) {
            return result;
        }
    }
    return {false, "No free position near barracks"};
}

CommandResult GameMediator::heal(std::size_t unitId, std::size_t targetId) {
    auto unit = findOwnedUnit(unitId);
    auto target = findOwnedUnit(targetId);
    const Resources cost{0, 0, 10, 0};
    if (!unit || !target || base.isDestroyed()) {
        return {false, "Unit or target unavailable"};
    }
    if (target->getHealth().getValue() == target->getMaxHealth()) {
        return {false, "Target already at full health"};
    }
    if (!base.canSpendResources(cost)) {
        return {false, "Not enough energy"};
    }
    target->restoreHealth(20);
    base.spendResources(cost);
    return {true, "Target healed"};
}

CommandResult GameMediator::collectResource(std::size_t unitId, std::size_t sourceId) {
    auto unit = findOwnedUnit(unitId);
    if (!unit || sourceId == 0 || base.isDestroyed()) {
        return {false, "Invalid unit or resource source"};
    }
    // Номер источника соответствует номеру клетки, начиная с 1
    const auto width = static_cast<std::size_t>(field.getWidth());
    if (width == 0 || (sourceId - 1) / width >= static_cast<std::size_t>(field.getHeight())) {
        return {false, "Resource source not found"};
    }
    const int x = static_cast<int>((sourceId - 1) % width);
    const int y = static_cast<int>((sourceId - 1) / width);
    if (unit->getX() != x || unit->getY() != y ||
        !dynamic_cast<const TreasureChest*>(field.getNeutralObjectAt(x, y))) {
        return {false, "Unit must stand on a resource chest"};
    }
    const int goldBefore = base.getResources().gold;
    try {
        if (!controller.interactWithNeutralObject(x, y)) {
            return {false, "Resource already collected"};
        }
    }
    catch (const std::overflow_error&) {
        return {false, "Resource limit reached"};
    }
    recordGameLog(field.logger_, "INFO", UnitLogSource{*unit}, "Collected ",
                  base.getResources().gold - goldBefore, " gold with ", *unit);
    return {true, "Resource collected"};
}

CommandResult GameMediator::interact(std::size_t unitId) {
    auto unit = findOwnedUnit(unitId);
    if (!unit || base.isDestroyed()) {
        return {false, "Unit unavailable"};
    }
    const int x = unit->getX();
    const int y = unit->getY();
    const NeutralObject* object = field.getNeutralObjectAt(x, y);
    if (!object) {
        return {false, "No neutral object at unit position"};
    }
    if (dynamic_cast<const TreasureChest*>(object)) {
        const auto sourceId = static_cast<std::size_t>(y) * field.getWidth() + x + 1;
        return collectResource(unitId, sourceId);
    }
    if (dynamic_cast<const Altar*>(object)) {
        try {
            if (!controller.interactWithNeutralObject(x, y)) {
                return {false, "Interaction unavailable"};
            }
        }
        catch (const std::overflow_error&) {
            return {false, "Bonus exceeds unit limits"};
        }
    } else if (!controller.interactWithNeutralObject(x, y)) {
        return {false, "Interaction unavailable"};
    }
    return {true, "Interaction completed"};
}

CommandResult GameMediator::endTurn() {
    if (base.isDestroyed()) {
        return {false, "Base is destroyed"};
    }
    controller.endTurn();
    return {true, "Turn completed: " + std::to_string(controller.getCurrentTurn())};
}

CommandResult GameMediator::getStats(const std::string& section) const {
    if (section != "all" && section != "units" && section != "buildings" &&
        section != "resources" && section != "research") {
        return {false, "Unknown statistics section"};
    }
    std::ostringstream out;
    const GameField& view = field;
    if (section == "all") {
        out << "Turn: " << controller.getCurrentTurn() << '\n'
            << "Base HP: " << base.getHealth() << ", units: "
            << base.getUnitCount() << '/' << base.getMaxUnits() << '\n';
    }
    if (section == "all" || section == "units") {
        out << "Units: " << view.size() << '\n';
        for (const Unit& unit : view) {
            out << "ID: " << unit.getId() << ' ' << unit.getType()
                << " at (" << unit.getX() << ',' << unit.getY() << ")"
                << " HP: " << unit.getHealth().getValue() << '/' << unit.getMaxHealth()
                << " attack: " << unit.getEffectiveAttack()
                << " defense: " << unit.getEffectiveDefense()
                << " speed: " << unit.getCurrentSpeed() << '\n';
        }
    }
    if (section == "all" || section == "buildings") {
        out << "Buildings: " << view.getBuildings().size() << '\n';
        for (const Building& building : view.getBuildings()) {
            out << "ID: " << building.id << ' ' << building.type
                << " at (" << building.x << ',' << building.y << ")"
                << " allocated wood: " << building.allocated.wood
                << ", metal: " << building.allocated.metal
                << ", energy: " << building.allocated.energy
                << ", gold: " << building.allocated.gold << '\n';
        }
    }
    if (section == "all" || section == "resources") {
        const Resources& resources = base.getResources();
        out << "Resources: wood=" << resources.wood << ", metal=" << resources.metal
            << ", energy=" << resources.energy << ", gold=" << resources.gold << '\n';
        out << "Resource sources:\n";
        for (int y = 0; y < view.getHeight(); ++y) {
            for (int x = 0; x < view.getWidth(); ++x) {
                if (const auto* chest = dynamic_cast<const TreasureChest*>(view.getNeutralObjectAt(x, y))) {
                    out << "Chest ID: " << static_cast<std::size_t>(y) * view.getWidth() + x + 1
                        << " at (" << x << ',' << y << ") - "
                        << (chest->isCollected() ? "collected" : "available") << '\n';
                }
            }
        }
    }
    if (section == "all" || section == "research") {
        out << "Research: attack_upgrade "
            << (base.hasAttackUpgrade() ? "completed" : "not completed") << '\n';
    }
    return {true, out.str()};
}
