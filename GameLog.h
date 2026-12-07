#pragma once

#include <cstdio>
#include <sstream>

#include "Loggers.h"
#include "Unit.h"

struct UnitLogSource {
    const Unit& unit;
};

inline std::ostream& operator<<(std::ostream& out, UnitLogSource source) {
    return out << "UNIT:" << source.unit.getType();
}

template <class Source, class... Parts>
void recordGameLog(const std::weak_ptr<ILogger>& loggerRef, const char* level,
                   const Source& source, const Parts&... parts) noexcept {
    auto logger = loggerRef.lock();
    if (!logger || !logger->isEnabled()) {
        return;
    }
    try {
        std::ostringstream sourceText;
        sourceText << source;
        std::ostringstream message;
        (message << ... << parts);
        logger->log(LogEvent(level, sourceText.str(), message.str()));
    }
    catch (...) {
        // Сбой журнала не должен прерывать игру
        std::fputs("Warning: cannot write game log\n", stderr);
    }
}
