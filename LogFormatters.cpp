#include "LogFormatters.h"

#include <sstream>
#include <stdexcept>

namespace {
std::size_t utf8Length(const std::string& value, std::size_t start) {
    const auto first = static_cast<unsigned char>(value[start]);
    std::size_t length;
    if (first >= 0xc2 && first <= 0xdf) {
        length = 2;
    } else if (first >= 0xe0 && first <= 0xef) {
        length = 3;
    } else if (first >= 0xf0 && first <= 0xf4) {
        length = 4;
    } else {
        return 0;
    }
    if (value.size() - start < length) {
        return 0;
    }
    const auto second = static_cast<unsigned char>(value[start + 1]);
    // Эти границы исключают суррогаты и слишком длинные кодировки
    if ((first == 0xe0 && second < 0xa0) || (first == 0xed && second > 0x9f) ||
        (first == 0xf0 && second < 0x90) || (first == 0xf4 && second > 0x8f)) {
        return 0;
    }
    for (std::size_t i = 1; i < length; ++i) {
        const auto next = static_cast<unsigned char>(value[start + i]);
        if (next < 0x80 || next > 0xbf) {
            return 0;
        }
    }
    return length;
}

void writeJsonField(std::ostream& out, const std::string& value) {
    const char hex[] = "0123456789abcdef";
    out << '"';
    for (std::size_t i = 0; i < value.size(); ++i) {
        const auto c = static_cast<unsigned char>(value[i]);
        if (c >= 0x80) {
            const auto length = utf8Length(value, i);
            if (length == 0) {
                out << "\\ufffd";
            } else {
                out << value.substr(i, length);
                i += length - 1;
            }
        } else if (c == '"' || c == '\\') {
            out << '\\' << c;
        } else if (c < 0x20) {
            out << "\\u00" << hex[c >> 4] << hex[c & 0x0f];
        } else {
            out << c;
        }
    }
    out << '"';
}

void writeCsvField(std::ostream& out, const std::string& value) {
    const bool quoted = value.find('"') != std::string::npos;
    if (quoted) out << '"';
    for (char c : value) {
        if (c == ';' || c == '\n' || c == '\r') {
            out << ' ';
        } else if (c == '"') {
            out << "\"\"";
        } else {
            out << c;
        }
    }
    if (quoted) out << '"';
}

std::string singleLine(std::string value) {
    for (char& c : value) {
        if (c == '\n' || c == '\r') c = ' ';
    }
    return value;
}
}

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << '[' << singleLine(event.timestamp) << "] [" << singleLine(event.level)
        << "] [" << singleLine(event.source) << "] " << singleLine(event.message);
    return out.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << "{\"timestamp\": ";
    writeJsonField(out, event.timestamp);
    out << ", \"level\": ";
    writeJsonField(out, event.level);
    out << ", \"source\": ";
    writeJsonField(out, event.source);
    out << ", \"message\": ";
    writeJsonField(out, event.message);
    out << '}';
    return out.str();
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    writeCsvField(out, event.timestamp);
    out << ';';
    writeCsvField(out, event.level);
    out << ';';
    writeCsvField(out, event.source);
    out << ';';
    writeCsvField(out, event.message);
    return out.str();
}

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv") return std::make_shared<CsvFormatter>();
    throw std::invalid_argument("Unknown log format: " + type);
}
