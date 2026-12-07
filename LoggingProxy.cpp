#include "LoggingProxy.h"

#include <stdexcept>
#include <utility>

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<NullLogger>()), formatter_(createFormatter("text")) {}

void LoggingProxy::log(const LogEvent& event) {
    if (isEnabled()) {
        writeLine(formatter_->format(event));
    }
}

void LoggingProxy::writeLine(const std::string& line) {
    currentLogger_->writeLine(line);
}

bool LoggingProxy::isEnabled() const noexcept {
    return currentLogger_->isEnabled();
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) {
        throw std::invalid_argument("Logger is missing");
    }
    logger->setFormatter(formatter_);
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Log formatter is missing");
    }
    currentLogger_->setFormatter(formatter);
    formatter_ = std::move(formatter);
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "file" && !filename.empty()) {
        setLogger(std::make_unique<FileLogger>(filename));
    } else if (type == "console" && filename.empty()) {
        setLogger(std::make_unique<ConsoleLogger>());
    } else if (type == "null" && filename.empty()) {
        setLogger(std::make_unique<NullLogger>());
    } else {
        throw std::invalid_argument("Usage: set_logger console | file <filename> | null");
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    setFormatter(createFormatter(type));
}
