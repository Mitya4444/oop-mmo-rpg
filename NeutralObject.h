#pragma once

#include <memory>

class Unit;
class IInteractionStrategy;

class NeutralObject {
public:
    explicit NeutralObject(
        std::shared_ptr<IInteractionStrategy> strategy = nullptr
    );

    virtual ~NeutralObject() = default;

    virtual bool interact(Unit& unit) = 0;

protected:
    const std::shared_ptr<IInteractionStrategy> strategy;
};
