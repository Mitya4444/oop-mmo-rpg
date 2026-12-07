#pragma once

#include "Loggers.h"

class LoggingProxy : public ILogger {
public:
    LoggingProxy();

    void log(const LogEvent& event) override;
    void writeLine(const std::string& line) override;
    bool isEnabled() const noexcept override;
    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    void setLoggerFromString(const std::string& type, const std::string& filename = {});
    void setFormatterFromString(const std::string& type);

private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;
};
