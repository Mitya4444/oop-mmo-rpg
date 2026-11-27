#pragma once

#include <memory>
#include <string>

#include "Command.h"

class GameFacade;

class Handler {
public:
    explicit Handler(GameFacade& facade);
    virtual ~Handler() = default;

    void setNext(std::unique_ptr<Handler> next);
    virtual CommandResult handle(const std::string& cmd) = 0;

protected:
    CommandResult passToNext(const std::string& cmd);
    GameFacade& facade_;

private:
    std::unique_ptr<Handler> next_;
};
