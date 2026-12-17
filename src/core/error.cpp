#include "chad/core/error.h"

#include <string>

#include "chad/core/text.h"
#include "prelude.h"

namespace chad {

namespace {

std::string preludeLineName(int line) {
    for (const PreludeFile& file : PRELUDE_FILES) {
        const int lines = countLines(file.source);
        if (line <= lines) return std::string(file.name) + " line " + std::to_string(line);

        line -= lines;
    }

    return "prelude line " + std::to_string(line);
}

}

Error errorAt(int line, const std::string& kind, const std::string& detail) {
    std::string message = lineName(line) + ": " + kind;
    if (!detail.empty()) {
        message += " -- " + detail;
    }
    Error error(message);
    error.line = line;
    return error;
}

std::string lineName(int line) {
    if (line < 0) return preludeLineName(-line);

    return "line " + std::to_string(line);
}

}