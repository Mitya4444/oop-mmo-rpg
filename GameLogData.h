#pragma once

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <string>

struct UnitLogData {
    std::string type;
    std::size_t id = 0;
    int x = 0;
    int y = 0;
    int health = 0;
    int maxHealth = 0;
};

struct BaseLogData {
    int x = 0;
    int y = 0;
    int health = 0;
    int unitCount = 0;
    int maxUnits = 0;
};

struct NeutralObjectLogData {
    std::string type;
};

std::optional<UnitLogData> readUnitLogData(std::istream& input);
std::optional<BaseLogData> readBaseLogData(std::istream& input);
std::optional<NeutralObjectLogData> readNeutralObjectLogData(std::istream& input);
