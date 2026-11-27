#pragma once

#include <string>

class GameMediator;

struct CommandResult {
    bool success;
    std::string message;
};

class Command {
public:
    virtual ~Command() = default;
    virtual CommandResult execute(GameMediator& receiver) const = 0;
};
