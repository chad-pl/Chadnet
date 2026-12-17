#pragma once

#include <string>

struct Arguments {
    std::string path;
    bool wantsCount = false;

    std::string message; // set by --help and --version
    std::string error;
};

Arguments parseArguments(int argc, char** argv);