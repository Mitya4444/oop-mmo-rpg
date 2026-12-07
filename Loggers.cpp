#include "Loggers.h"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
std::shared_ptr<ILogFormatter> requireFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Log formatter is missing");
    }
    return formatter;
}
}

ConsoleLogger::ConsoleLogger() : formatter_(createFormatter("text")) {}

void ConsoleLogger::log(const LogEvent& event) {
    writeLine(formatter_->format(event));
}

void ConsoleLogger::writeLine(const std::string& line) {
    if (!(std::cout << line << '\n')) {
        throw std::runtime_error("Cannot write to console log");
    }
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = requireFormatter(std::move(formatter));
}

FileLogger::FileLogger(const std::string& filename)
    : file_(filename, std::ios::app), formatter_(createFormatter("text")) {
    if (!file_) {
        throw std::runtime_error("Cannot open log file: " + filename);
    }
}

void FileLogger::log(const LogEvent& event) {
    writeLine(formatter_->format(event));
}

void FileLogger::writeLine(const std::string& line) {
    file_ << line << '\n';
    if (!file_.flush()) {
        throw std::runtime_error("Cannot write to log file");
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = requireFormatter(std::move(formatter));
}
