#include "GameController.h"

#include <iostream>
#include <stdexcept>


GameController::GameController(Base& base, GameField& field)
    : base(base), field(field), currentTurn(0) {
    if (!field.placeBase(base)) {
        throw std::invalid_argument("GameController: invalid base position");
    }
}

std::shared_ptr<Unit> GameController::createUnit(UnitKind type, int x, int y) {
    std::shared_ptr<Unit> unit = base.createUnit(type, x, y, field);
    if (unit) {
        std::cout << "[GameController] Created " << unit->getType()
                  << " at (" << x << "," << y << ")\n";
    }
    return unit;
}

bool GameController::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (!field.moveUnit(fromX, fromY, toX, toY)) {
        return false;
    }

    const Unit* unit = field.getUnit(toX, toY);
    std::cout << "[GameController] Moved " << unit->getType()
              << " to (" << toX << "," << toY << ")"
              << ", speed=" << unit->getCurrentSpeed() << '\n';
    return true;
}

bool GameController::damageUnit(int x, int y, int damage) {
    if (damage <= 0) {
        return false;
    }

    return field.damageUnit(x, y, damage);
}

bool GameController::interactWithNeutralObject(int x, int y) {
    std::shared_ptr<Unit> unit = field.getSharedUnit(x, y);
    NeutralObject* object = field.getMutableNeutralObject(x, y);

    if (!unit || !object || !object->interact(*unit)) {
        return false;
    }

    return true;
}

void GameController::endTurn() {
    ++currentTurn;

    for (Unit& unit : field) {
        unit.advanceTurn();
    }
}

std::size_t GameController::getCurrentTurn() const {
    return currentTurn;
}