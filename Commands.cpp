#include "Commands.h"
#include "GameMediator.h"

CreateUnitCommand::CreateUnitCommand(UnitKind type, int x, int y)
    : type(type), x(x), y(y) {}

CommandResult CreateUnitCommand::execute(GameMediator& receiver) const {
    return receiver.createUnit(type, x, y);
}

MoveUnitCommand::MoveUnitCommand(std::size_t unitId, int x, int y)
    : unitId(unitId), x(x), y(y) {}

CommandResult MoveUnitCommand::execute(GameMediator& receiver) const {
    return receiver.moveUnit(unitId, x, y);
}

AttackCommand::AttackCommand(std::size_t unitId, std::size_t targetId)
    : unitId(unitId), targetId(targetId) {}

CommandResult AttackCommand::execute(GameMediator& receiver) const {
    return receiver.attack(unitId, targetId);
}

CollectResourceCommand::CollectResourceCommand(std::size_t unitId, std::size_t sourceId)
    : unitId(unitId), sourceId(sourceId) {}

CommandResult CollectResourceCommand::execute(GameMediator& receiver) const {
    return receiver.collectResource(unitId, sourceId);
}

HealCommand::HealCommand(std::size_t unitId, std::size_t targetId)
    : unitId(unitId), targetId(targetId) {}

CommandResult HealCommand::execute(GameMediator& receiver) const {
    return receiver.heal(unitId, targetId);
}

BuildBuildingCommand::BuildBuildingCommand(const std::string& type, int x, int y)
    : type(type), x(x), y(y) {}

CommandResult BuildBuildingCommand::execute(GameMediator& receiver) const {
    return receiver.buildBuilding(type, x, y);
}

ResearchCommand::ResearchCommand(const std::string& name)
    : name(name) {}

CommandResult ResearchCommand::execute(GameMediator& receiver) const {
    return receiver.research(name);
}

DistributeResourcesCommand::DistributeResourcesCommand(const std::string& resource,
                                                       const std::string& building, int amount)
    : resource(resource), building(building), amount(amount) {}

CommandResult DistributeResourcesCommand::execute(GameMediator& receiver) const {
    return receiver.distributeResources(resource, building, amount);
}

ProduceUnitCommand::ProduceUnitCommand(UnitKind type, std::size_t buildingId)
    : type(type), buildingId(buildingId) {}

CommandResult ProduceUnitCommand::execute(GameMediator& receiver) const {
    return receiver.produceUnit(type, buildingId);
}

StatsCommand::StatsCommand(const std::string& section)
    : section(section) {}

CommandResult StatsCommand::execute(GameMediator& receiver) const {
    return receiver.getStats(section);
}

InteractCommand::InteractCommand(std::size_t unitId)
    : unitId(unitId) {}

CommandResult InteractCommand::execute(GameMediator& receiver) const {
    return receiver.interact(unitId);
}

CommandResult EndTurnCommand::execute(GameMediator& receiver) const {
    return receiver.endTurn();
}
