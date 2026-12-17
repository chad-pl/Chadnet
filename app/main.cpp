#include <cstdint>
#include <iostream>
#include <optional>
#include <string>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#include "chad/core/error.h"
#include "chad/core/file.h"
#include "chad/lang/compile.h"
#include "chad/lang/program.h"
#include "chad/net/engine.h"
#include "chad/runtime/io.h"
#include "cli.h"

namespace {

// take a wild guess who is responsible for this... Windows.
void useBinaryStreams() {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
}

}

int main(int argc, char** argv) {
    const Arguments parsed = parseArguments(argc, argv);

    if (!parsed.error.empty()) {
        std::cerr << parsed.error << std::endl;
        return 1;
    }
    if (!parsed.message.empty()) {
        std::cout << parsed.message << std::endl;
        return 0;
    }

    const std::optional<std::string> source = chad::readFile(parsed.path);
    if (!source) {
        std::cerr << "can't read `" << parsed.path << "`\n";
        return 1;
    }

    useBinaryStreams();

    chad::Io io;

    try {
        const chad::Program program = chad::compile(*source);
        const std::uint64_t interactions = chad::run(program, io);
        if (parsed.wantsCount) std::cerr << "interactions: " << interactions << "\n";
    } catch (const chad::Error& error) {
        io.flushOutput();
        std::cerr << error.what() << "\n";
        return 1;
    }

    return 0;
}