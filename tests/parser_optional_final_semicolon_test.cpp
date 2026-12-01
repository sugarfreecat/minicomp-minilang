#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>
#include <exception>
#include <string>

namespace {

bool parses(const std::string& source) {
    try {
        Lexer lexer(source);
        Parser parser(lexer.tokenize());
        parser.parseProgram();
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

}

int main() {
    assert(parses(
        "program finalwrite: begin "
        "write(1) "
        "end."
    ));

    assert(parses(
        "program nested: begin "
        "while x < 1 do begin "
        "x = x + 1 "
        "end; "
        "write(x) "
        "end."
    ));

    assert(!parses(
        "program missingseparator: begin "
        "a = 1 "
        "b = 2; "
        "end."
    ));
}
