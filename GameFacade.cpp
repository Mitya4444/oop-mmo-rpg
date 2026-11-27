#include "GameFacade.h"
#include "Commands.h"
#include "Handlers.h"

#include <utility>

GameFacade::GameFacade(Base& base, GameField& field)
    : mediator_(base, field) {
    auto prepend = [this](std::unique_ptr<Handler> handler) {
        handler->setNext(std::move(firstHandler_));
        firstHandler_ = std::move(handler);
    };

    prepend(std::make_unique<HelpHandler>(*this));
    prepend(std::make_unique<EndTurnHandler>(*this));
    prepend(std::make_unique<InteractHandler>(*this));
    prepend(std::make_unique<StatsHandler>(*this));
    prepend(std::make_unique<ProduceHandler>(*this));
    prepend(std::make_unique<DistributeHandler>(*this));
    prepend(std::make_unique<ResearchHandler>(*this));
    prepend(std::make_unique<BuildHandler>(*this));
    prepend(std::make_unique<HealHandler>(*this));
    prepend(std::make_unique<CollectHandler>(*this));
    prepend(std::make_unique<AttackHandler>(*this));
    prepend(std::make_unique<MoveHandler>(*this));
    prepend(std::make_unique<CreateHandler>(*this));
}

CommandResult GameFacade::execute(const Command& command) {
    return command.execute(mediator_);
}

CommandResult GameFacade::createUnit(UnitKind type, int x, int y) {
    return execute(CreateUnitCommand(type, x, y));
}

CommandResult GameFacade::moveUnit(std::size_t unitId, int x, int y) {
    return execute(MoveUnitCommand(unitId, x, y));
}

CommandResult GameFacade::attack(std::size_t unitId, std::size_t targetId) {
    return execute(AttackCommand(unitId, targetId));
}

CommandResult GameFacade::collectResource(std::size_t unitId, std::size_t sourceId) {
    return execute(CollectResourceCommand(unitId, sourceId));
}

CommandResult GameFacade::heal(std::size_t unitId, std::size_t targetId) {
    return execute(HealCommand(unitId, targetId));
}

CommandResult GameFacade::buildBuilding(const std::string& type, int x, int y) {
    return execute(BuildBuildingCommand(type, x, y));
}

CommandResult GameFacade::research(const std::string& name) {
    return execute(ResearchCommand(name));
}

CommandResult GameFacade::distributeResources(const std::string& resource,
                                              const std::string& building, int amount) {
    return execute(DistributeResourcesCommand(resource, building, amount));
}

CommandResult GameFacade::produceUnit(UnitKind type, std::size_t buildingId) {
    return execute(ProduceUnitCommand(type, buildingId));
}

CommandResult GameFacade::getStats(const std::string& section) {
    return execute(StatsCommand(section));
}

CommandResult GameFacade::interact(std::size_t unitId) {
    return execute(InteractCommand(unitId));
}

CommandResult GameFacade::endTurn() {
    return execute(EndTurnCommand());
}

CommandResult GameFacade::processInput(const std::string& input) {
    return firstHandler_->handle(input);
}
