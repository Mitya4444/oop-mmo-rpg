#include "UnitFactory.h"

#include <stdexcept>

UnitFactory::~UnitFactory() = default;

Unit* InfantryFactory::createUnit(UnitKind kind, int x, int y) const {
    switch (kind) {
    case UnitKind::Infantry:
        return new Infantry(x, y);
    case UnitKind::Swordsman:
        return new Swordsman(x, y);
    case UnitKind::Spearman:
        return new Spearman(x, y);
    default:
        throw std::invalid_argument("InfantryFactory: unsupported unit kind");
    }
}

Unit* ArcherFactory::createUnit(UnitKind kind, int x, int y) const {
    switch (kind) {
    case UnitKind::Archer:
        return new Archer(x, y);
    case UnitKind::LightArcher:
        return new LightArcher(x, y);
    case UnitKind::HeavyArcher:
        return new HeavyArcher(x, y);
    default:
        throw std::invalid_argument("ArcherFactory: unsupported unit kind");
    }
}

Unit* CavalryFactory::createUnit(UnitKind kind, int x, int y) const {
    switch (kind) {
    case UnitKind::Cataphract:
        return new Cataphract(x, y);
    case UnitKind::HorseArcher:
        return new HorseArcher(x, y);
    default:
        throw std::invalid_argument("CavalryFactory: unsupported unit kind");
    }
}

Unit* MageFactory::createUnit(UnitKind kind, int x, int y) const {
    if (kind != UnitKind::Mage) {
        throw std::invalid_argument("MageFactory: unsupported unit kind");
    }

    return new Mage(x, y);
}

Unit* FlyingUnitFactory::createUnit(UnitKind kind, int x, int y) const {
    if (kind != UnitKind::FlyingUnit) {
        throw std::invalid_argument("FlyingUnitFactory: unsupported unit kind");
    }

    return new FlyingUnit(x, y);
}