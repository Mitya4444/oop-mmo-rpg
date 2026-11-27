#include "NeutralObject.h"

#include <utility>

NeutralObject::NeutralObject(
    std::shared_ptr<IInteractionStrategy> strategy)
    : strategy(std::move(strategy)) {}