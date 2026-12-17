#pragma once

#include <stdexcept>
#include <string>

namespace chad {

// a negative line number means a line in the prelude

struct Error : std::runtime_error {
    using std::runtime_error::runtime_error;

    int line = 0;
};

Error errorAt(int line, const std::string& kind, const std::string& detail = "");

std::string lineName(int line);

}