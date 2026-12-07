#pragma once

#include <string>

struct LogEvent {
    LogEvent(std::string level, std::string source, std::string message);

    static std::string getCurrentTimestamp();

    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;
};
