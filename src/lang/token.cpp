#include "chad/lang/token.h"

#include <string>
#include <variant>

#include "chad/lang/syntax.h"

namespace chad {

namespace {

// 1 overload per token
struct TokenDescriber {
    std::string operator()(const token::Breed& breed) const {
        return quoted(breed.name);
    }

    std::string operator()(const token::Name& name) const {
        return quoted(name.name);
    }

    std::string operator()(const token::Keyword& keyword) const {
        return quoted(std::string(spelling(keyword.keyword)));
    }

    std::string operator()(const token::Symbol& symbol) const {
        return quoted(std::string(spelling(symbol.symbol)));
    }

    std::string operator()(const token::Number& number) const {
        return quoted(number.text);
    }

    std::string operator()(const token::Char& character) const {
        return quoted(character.text);
    }

    std::string operator()(const token::String&) const {
        return "a string";
    }

    std::string operator()(const token::Newline&) const {
        return "the end of the line";
    }

    std::string operator()(const token::End&) const {
        return "the end of the file";
    }

    static std::string quoted(const std::string& text) {
        return "`" + text + "`";
    }
};

}

std::string describe(const Token& token) {
    return std::visit(TokenDescriber{}, token.data);
}

}