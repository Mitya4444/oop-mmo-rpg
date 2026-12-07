#pragma once

#include <fstream>
#include <memory>

#include "LogFormatters.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void writeLine(const std::string& line) = 0;
    virtual bool isEnabled() const noexcept { return true; }
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) = 0;
};

class ConsoleLogger : public ILogger {
public:
    ConsoleLogger();
    void log(const LogEvent& event) override;
    void writeLine(const std::string& line) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

private:
    std::shared_ptr<ILogFormatter> formatter_;
};

class FileLogger : public ILogger {
public:
    explicit FileLogger(const std::string& filename);
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void writeLine(const std::string& line) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

private:
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void writeLine(const std::string&) override {}
    bool isEnabled() const noexcept override { return false; }
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
};
