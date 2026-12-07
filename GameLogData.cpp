#include "GameLogData.h"

#include <cctype>
#include <charconv>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>

#include "Base.h"
#include "NeutralObject.h"
#include "Unit.h"

namespace {
template <class Number>
bool readNumber(std::istream& record, Number& number) {
    std::string text;
    if (!(record >> text)) {
        return false;
    }
    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, number);
    return result.ec == std::errc{} && result.ptr == end;
}

bool atEnd(std::istringstream& record) {
    record >> std::ws;
    return record.eof();
}
}

std::ostream& operator<<(std::ostream& out, const Unit& unit) {
    return out << "Unit " << std::quoted(unit.getType()) << ' ' << unit.getId()
               << ' ' << unit.getX() << ' ' << unit.getY() << ' '
               << unit.getHealth().getValue() << ' ' << unit.getMaxHealth();
}

std::ostream& operator<<(std::ostream& out, const Base& base) {
    return out << "Base " << base.getX() << ' ' << base.getY() << ' '
               << base.getHealth() << ' ' << base.getUnitCount() << ' '
               << base.getMaxUnits();
}

std::ostream& operator<<(std::ostream& out, const NeutralObject& object) {
    return out << "NeutralObject " << std::quoted(object.getLogName());
}

std::optional<UnitLogData> readUnitLogData(std::istream& input) {
    std::string line;
    if (!std::getline(input, line)) {
        return std::nullopt;
    }
    std::istringstream record(line);
    UnitLogData data;
    std::string label;
    if (!(record >> label >> std::quoted(data.type)) || label != "Unit" ||
        data.type.empty() || !std::isspace(record.peek()) ||
        !readNumber(record, data.id) || data.id == 0 ||
        !readNumber(record, data.x) || !readNumber(record, data.y) ||
        !readNumber(record, data.health) || !readNumber(record, data.maxHealth) ||
        data.health < 0 || data.health > data.maxHealth || !atEnd(record)) {
        return std::nullopt;
    }
    return data;
}

std::optional<BaseLogData> readBaseLogData(std::istream& input) {
    std::string line;
    if (!std::getline(input, line)) {
        return std::nullopt;
    }
    std::istringstream record(line);
    BaseLogData data;
    std::string label;
    if (!(record >> label) || label != "Base" ||
        !readNumber(record, data.x) || !readNumber(record, data.y) ||
        !readNumber(record, data.health) || !readNumber(record, data.unitCount) ||
        !readNumber(record, data.maxUnits) ||
        data.x < 0 || data.y < 0 || data.health < 0 ||
        data.unitCount < 0 || data.unitCount > data.maxUnits || !atEnd(record)) {
        return std::nullopt;
    }
    return data;
}

std::optional<NeutralObjectLogData> readNeutralObjectLogData(std::istream& input) {
    std::string line;
    if (!std::getline(input, line)) {
        return std::nullopt;
    }
    std::istringstream record(line);
    NeutralObjectLogData data;
    std::string label;
    if (!(record >> label >> std::quoted(data.type)) || label != "NeutralObject" ||
        data.type.empty() || !atEnd(record)) {
        return std::nullopt;
    }
    return data;
}
