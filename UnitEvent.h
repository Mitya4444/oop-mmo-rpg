#pragma once

#include <chrono>
#include <cstddef>

enum class UnitEventType {
    Created,
    Damaged,
    Destroyed
};

struct UnitEvent {
    UnitEventType type;
    std::size_t unitId;
    int damage;
    std::chrono::system_clock::time_point timestamp;
};