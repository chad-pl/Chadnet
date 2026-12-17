#include "cli.h"

namespace {

const char* const USAGE = "usage: chad [-c] <file.chad>\n"
                          "\n"
                          "  -c, --count    print the number of interactions at the end\n"
                          "  -v, --version  print the version\n"
                          "  -h, --help     print this\n";

const char* const VERSION = "chad " CHAD_VERSION;

bool isOption(const std::string& argument) {
    return argument.size() > 1 && argument[0] == '-';
}

Arguments printing(const std::string& message) {
    Arguments parsed;
    parsed.message = message;
    return parsed;
}

Arguments failed(const std::string& error) {
    Arguments parsed;
    parsed.error = error;
    return parsed;
}

}

Arguments parseArguments(int argc, char** argv) {
    Arguments parsed;

    for (int i = 1; i < argc; i++) {
        const std::string arg = argv[i];

        if (arg == "-v" || arg == "--version") {
            return printing(VERSION);
        } else if (arg == "-h" || arg == "--help") {
            return printing(USAGE);
        } else if (arg == "-c" || arg == "--count") {
            parsed.wantsCount = true;
        } else if (isOption(arg)) {
            return failed("unknown option `" + arg + "` -- use -h for help");
        } else if (parsed.path.empty()) {
            parsed.path = arg;
        } else {
            return failed("too many arguments -- usage: chad <file.chad>");
        }
    }

    if (parsed.path.empty()) return failed("no input file -- usage: chad <file.chad>");

    return parsed;
}