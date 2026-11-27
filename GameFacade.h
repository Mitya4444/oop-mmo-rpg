#pragma once

#include "GameMediator.h"
#include "Handler.h"

class GameFacade {
public:
    GameFacade(Base& base, GameField& field);

    CommandResult createUnit(UnitKind type, int x, int y);
    CommandResult moveUnit(std::size_t unitId, int x, int y);
    CommandResult attack(std::size_t unitId, std::size_t targetId);
    CommandResult collectResource(std::size_t unitId, std::size_t sourceId);
    CommandResult heal(std::size_t unitId, std::size_t targetId);
    CommandResult buildBuilding(const std::string& type, int x, int y);
    CommandResult research(const std::string& name);
    CommandResult distributeResources(const std::string& resource,
                                      const std::string& building, int amount);
    CommandResult produceUnit(UnitKind type, std::size_t buildingId);
    CommandResult getStats(const std::string& section = "all");

    CommandResult interact(std::size_t unitId);
    CommandResult endTurn();
    CommandResult processInput(const std::string& input);

private:
    CommandResult execute(const Command& command);
    GameMediator mediator_;
    std::unique_ptr<Handler> firstHandler_;
};
