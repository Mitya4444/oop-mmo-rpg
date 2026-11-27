#pragma once

#include <cstddef>
#include <memory>

#include "Base.h"
#include "GameField.h"
#include "TerrainMap.h"

class GameController {
public:
    GameController(Base& base, GameField& field);
    ~GameController();
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;

    std::shared_ptr<Unit> createUnit(UnitKind type, int x, int y);

    bool moveUnit(int fromX, int fromY, int toX, int toY);
    bool damageUnit(int x, int y, int damage);
    bool damageBase(int damage);
    bool interactWithNeutralObject(int x, int y);

    void endTurn();

    std::size_t getCurrentTurn() const;

private:
    Base& base;
    GameField& field;
};