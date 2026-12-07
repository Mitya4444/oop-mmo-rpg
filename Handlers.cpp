#include "Handlers.h"
#include "GameFacade.h"

#include <cctype>
#include <charconv>
#include <sstream>
#include <utility>

namespace {
bool readUnitType(std::string name, UnitKind& type) {
    for (char& c : name) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    const std::pair<const char*, UnitKind> types[] = {
        {"swordsman", UnitKind::Swordsman}, {"spearman", UnitKind::Spearman},
        {"lightarcher", UnitKind::LightArcher}, {"heavyarcher", UnitKind::HeavyArcher},
        {"cataphract", UnitKind::Cataphract}, {"horsearcher", UnitKind::HorseArcher}
    };
    for (const auto& entry : types) {
        if (name == entry.first) {
            type = entry.second;
            return true;
        }
    }
    return false;
}

bool readId(const std::string& token, std::size_t& id) {
    const char* end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, id);
    return result.ec == std::errc{} && result.ptr == end && id != 0;
}

bool atEnd(std::istringstream& input) {
    input >> std::ws;
    return input.eof();
}

bool readPosition(std::istringstream& input, int& x, int& y) {
    char comma;
    if (!(input >> x >> comma >> y) || comma != ',' || x < 0 || y < 0) {
        return false;
    }
    return atEnd(input);
}
}

CommandResult CreateHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, typeName, at;
    input >> action;
    if (action != "create") {
        return passToNext(cmd);
    }

    int x, y;
    if (!(input >> object >> typeName >> at) || object != "unit" ||
        at != "at" || !readPosition(input, x, y)) {
        return {false, "Usage: create unit <type> at <x>,<y>"};
    }
    UnitKind type;
    if (!readUnitType(typeName, type)) {
        return {false, "Unknown unit type"};
    }
    return facade_.createUnit(type, x, y);
}

CommandResult MoveHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, idText, to;
    input >> action;
    if (action != "move") {
        return passToNext(cmd);
    }

    std::size_t id;
    int x, y;
    if (!(input >> object >> idText >> to) || object != "unit" ||
        to != "to" || !readId(idText, id) || !readPosition(input, x, y)) {
        return {false, "Usage: move unit <id> to <x>,<y>"};
    }
    return facade_.moveUnit(id, x, y);
}

CommandResult AttackHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, idText, keyword, targetIdText;
    input >> action;
    if (action != "attack") {
        return passToNext(cmd);
    }

    std::size_t id, targetId;
    if (!(input >> object >> idText >> keyword >> targetIdText) ||
        object != "unit" || keyword != "target" || !readId(idText, id) ||
        !readId(targetIdText, targetId) || !atEnd(input)) {
        return {false, "Usage: attack unit <id> target <targetId>"};
    }
    return facade_.attack(id, targetId);
}

CommandResult CollectHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, idText, keyword, sourceIdText;
    input >> action;
    if (action != "collect") {
        return passToNext(cmd);
    }

    std::size_t id, sourceId;
    if (!(input >> object >> idText >> keyword >> sourceIdText) ||
        object != "unit" || keyword != "from" || !readId(idText, id) ||
        !readId(sourceIdText, sourceId) || !atEnd(input)) {
        return {false, "Usage: collect unit <id> from <sourceId>"};
    }
    return facade_.collectResource(id, sourceId);
}

CommandResult HealHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, idText, keyword, targetIdText;
    input >> action;
    if (action != "heal") {
        return passToNext(cmd);
    }

    std::size_t id, targetId;
    if (!(input >> object >> idText >> keyword >> targetIdText) ||
        object != "unit" || keyword != "target" || !readId(idText, id) ||
        !readId(targetIdText, targetId) || !atEnd(input)) {
        return {false, "Usage: heal unit <id> target <targetId>"};
    }
    return facade_.heal(id, targetId);
}

CommandResult BuildHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, type, at;
    input >> action;
    if (action != "build") {
        return passToNext(cmd);
    }

    int x, y;
    if (!(input >> type >> at) || at != "at" || !readPosition(input, x, y)) {
        return {false, "Usage: build <type> at <x>,<y>"};
    }
    return facade_.buildBuilding(type, x, y);
}

CommandResult ResearchHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, name;
    input >> action;
    if (action != "research") {
        return passToNext(cmd);
    }

    if (!(input >> name) || !atEnd(input)) {
        return {false, "Usage: research <name>"};
    }
    return facade_.research(name);
}

CommandResult ProduceHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, typeName, keyword, buildingIdText;
    input >> action;
    if (action != "produce") {
        return passToNext(cmd);
    }

    std::size_t buildingId;
    if (!(input >> typeName >> keyword >> buildingIdText) || keyword != "in" ||
        !readId(buildingIdText, buildingId) || !atEnd(input)) {
        return {false, "Usage: produce <type> in <buildingId>"};
    }
    UnitKind type;
    if (!readUnitType(typeName, type)) {
        return {false, "Unknown unit type"};
    }
    return facade_.produceUnit(type, buildingId);
}

CommandResult DistributeHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, resource, keyword, building, amountText;
    input >> action;
    if (action != "distribute") {
        return passToNext(cmd);
    }

    const std::string usage = "Usage: distribute <resource> to <building> <amount>";
    if (!(input >> resource >> keyword >> building >> amountText) ||
        keyword != "to" || !atEnd(input)) {
        return {false, usage};
    }
    int amount = 0;
    const char* end = amountText.data() + amountText.size();
    const auto result = std::from_chars(amountText.data(), end, amount);
    if (result.ec != std::errc{} || result.ptr != end || amount <= 0) {
        return {false, usage};
    }
    return facade_.distributeResources(resource, building, amount);
}

CommandResult StatsHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, section;
    input >> action;
    if (action != "stats") {
        return passToNext(cmd);
    }

    if (atEnd(input)) {
        return facade_.getStats();
    }
    if (!(input >> section) || !atEnd(input)) {
        return {false, "Usage: stats [all|units|buildings|resources|research]"};
    }
    return facade_.getStats(section);
}

CommandResult InteractHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, object, idText;
    input >> action;
    if (action != "interact") {
        return passToNext(cmd);
    }

    std::size_t id;
    if (!(input >> object >> idText) || object != "unit" ||
        !readId(idText, id) || !atEnd(input)) {
        return {false, "Usage: interact unit <id>"};
    }
    return facade_.interact(id);
}

CommandResult EndTurnHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action;
    input >> action;
    if (action != "endTurn") {
        return passToNext(cmd);
    }

    if (!atEnd(input)) {
        return {false, "Usage: endTurn"};
    }
    return facade_.endTurn();
}

CommandResult HelpHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action;
    input >> action;
    if (action != "help") {
        return passToNext(cmd);
    }

    if (!atEnd(input)) {
        return {false, "Usage: help"};
    }
    return {true,
        "create unit <type> at <x>,<y>\n"
        "move unit <id> to <x>,<y>\n"
        "attack unit <id> target <id>\n"
        "collect unit <id> from <sourceId>\n"
        "heal unit <id> target <id>\n"
        "build barracks at <x>,<y>\n"
        "research attack_upgrade\n"
        "distribute <wood|metal|energy|gold> to barracks <amount>\n"
        "produce <type> in <buildingId>\n"
        "stats [all|units|buildings|resources|research]\n"
        "interact unit <id>\n"
        "endTurn\n"
        "set_logger console | file <filename> | null\n"
        "set_format <text|json|csv>\n"
        "help\n"
        "exit\n"
        "Types: Swordsman, Spearman, LightArcher, HeavyArcher, Cataphract, "
        "HorseArcher\n"
        "Coordinates start at 0. Use stats units and stats buildings to find IDs.\n"
        "Use stats resources to find chest IDs. Stand on a chest to collect it.\n"};
}

CommandResult LoggingHandler::handle(const std::string& cmd) {
    std::istringstream input(cmd);
    std::string action, type;
    input >> action;
    if (action == "set_format") {
        if (!(input >> type) || !atEnd(input)) {
            return {false, "Usage: set_format <text|json|csv>"};
        }
        return facade_.setLogFormat(type);
    }
    if (action != "set_logger") {
        return passToNext(cmd);
    }

    const std::string usage = "Usage: set_logger console | file <filename> | null";
    if (!(input >> type)) {
        return {false, usage};
    }
    std::string filename;
    if (type == "file") {
        input >> std::ws;
        if (input.peek() == '"') {
            input.get();
            if (!std::getline(input, filename, '"') || input.eof()) {
                return {false, usage};
            }
        } else {
            input >> filename;
        }
        if (filename.empty() || filename.find('\0') != std::string::npos) {
            return {false, usage};
        }
    }
    if (!atEnd(input)) {
        return {false, usage};
    }
    return facade_.setLogger(type, filename);
}
