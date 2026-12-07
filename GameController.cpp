#include "GameController.h"
#include "GameLog.h"

#include <iostream>
#include <stdexcept>


GameController::GameController(Base& base, GameField& field)
    : base(base), field(field) {
    if (base.controllerAttached) {
        throw std::invalid_argument("GameController: base already has a controller");
    }
    if (!field.placeBase(base)) {
        throw std::invalid_argument("GameController: invalid base position");
    }
    base.controllerAttached = true;
}

GameController::~GameController() {
    base.controllerAttached = false;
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

    const NeutralObject* current = field.getNeutralObjectAt(x, y);
    if (current == object) {
        recordGameLog(field.logger_, "INFO", "ENV", "Activated ", *current, " by ", *unit,
                      " at (", x, ',', y, ')');
    } else {
        recordGameLog(field.logger_, "INFO", "ENV", "Activated neutral object by ",
                      *unit, " at (", x, ',', y, ')');
    }
    return true;
}

bool GameController::damageBase(int damage) {
    if (damage <= 0 || base.isDestroyed() || base.pendingBaseDamage != 0) {
        return false;
    }
    base.pendingBaseDamage = damage;
    return true;
}

void GameController::endTurn() {
    if (base.pendingBaseDamage > 0) {
        base.takeDamage(base.pendingBaseDamage);
        base.pendingBaseDamage = 0;
    }

    for (Unit& unit : field) {
        unit.advanceTurn();
    }
    ++base.currentTurn;
}

std::size_t GameController::getCurrentTurn() const {
    return base.currentTurn;
}