#include "chad/core/text.h"

namespace chad {

bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

int countLines(const std::string& text) {
    int lines = 1;
    for (const char c : text) {
        if (c == '\n') lines++;
    }

    return lines;
}

}