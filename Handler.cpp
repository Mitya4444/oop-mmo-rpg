#include "Handler.h"

#include <utility>

Handler::Handler(GameFacade& facade) : facade_(facade) {}

void Handler::setNext(std::unique_ptr<Handler> next) {
    next_ = std::move(next);
}

CommandResult Handler::passToNext(const std::string& cmd) {
    if (next_) {
        return next_->handle(cmd);
    }
    return {false, "Unknown command. Type help."};
}
