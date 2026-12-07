#pragma once

#include <iosfwd>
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
    virtual const char* getLogName() const noexcept { return "NeutralObject"; }

protected:
    const std::shared_ptr<IInteractionStrategy> strategy;
};

std::ostream& operator<<(std::ostream& out, const NeutralObject& object);
