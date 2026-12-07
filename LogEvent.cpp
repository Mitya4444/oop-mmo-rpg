#include "LogEvent.h"

#include <ctime>
#include <stdexcept>
#include <utility>

LogEvent::LogEvent(std::string level, std::string source, std::string message)
    : timestamp(getCurrentTimestamp()), level(std::move(level)),
      source(std::move(source)), message(std::move(message)) {}

std::string LogEvent::getCurrentTimestamp() {
    const std::time_t now = std::time(nullptr);
    if (now == static_cast<std::time_t>(-1)) {
        throw std::runtime_error("Cannot get log timestamp");
    }
    const std::tm* utc = std::gmtime(&now);
    char timestamp[21];
    if (!utc || std::strftime(timestamp, sizeof(timestamp),
                              "%Y-%m-%dT%H:%M:%SZ", utc) == 0) {
        throw std::runtime_error("Cannot get log timestamp");
    }
    return timestamp;
}
