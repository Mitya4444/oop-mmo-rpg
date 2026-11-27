#pragma once

#include <cstddef>
#include <string>

#include "Command.h"
#include "UnitKind.h"

class CreateUnitCommand : public Command {
public:
    CreateUnitCommand(UnitKind type, int x, int y);
    CommandResult execute(GameMediator& receiver) const override;

private:
    UnitKind type;
    int x;
    int y;
};

class MoveUnitCommand : public Command {
public:
    MoveUnitCommand(std::size_t unitId, int x, int y);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::size_t unitId;
    int x;
    int y;
};

class AttackCommand : public Command {
public:
    AttackCommand(std::size_t unitId, std::size_t targetId);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::size_t unitId;
    std::size_t targetId;
};

class CollectResourceCommand : public Command {
public:
    CollectResourceCommand(std::size_t unitId, std::size_t sourceId);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::size_t unitId;
    std::size_t sourceId;
};

class HealCommand : public Command {
public:
    HealCommand(std::size_t unitId, std::size_t targetId);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::size_t unitId;
    std::size_t targetId;
};

class BuildBuildingCommand : public Command {
public:
    BuildBuildingCommand(const std::string& type, int x, int y);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::string type;
    int x;
    int y;
};

class ResearchCommand : public Command {
public:
    explicit ResearchCommand(const std::string& name);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::string name;
};

class DistributeResourcesCommand : public Command {
public:
    DistributeResourcesCommand(const std::string& resource, const std::string& building, int amount);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::string resource;
    std::string building;
    int amount;
};

class ProduceUnitCommand : public Command {
public:
    ProduceUnitCommand(UnitKind type, std::size_t buildingId);
    CommandResult execute(GameMediator& receiver) const override;

private:
    UnitKind type;
    std::size_t buildingId;
};

class StatsCommand : public Command {
public:
    explicit StatsCommand(const std::string& section = "all");
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::string section;
};

class InteractCommand : public Command {
public:
    explicit InteractCommand(std::size_t unitId);
    CommandResult execute(GameMediator& receiver) const override;

private:
    std::size_t unitId;
};

class EndTurnCommand : public Command {
public:
    CommandResult execute(GameMediator& receiver) const override;
};
