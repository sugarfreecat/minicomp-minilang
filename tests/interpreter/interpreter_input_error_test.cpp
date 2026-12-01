#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    Lexer lexer("program input: begin read(value); end.");
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);

    try {
        interpreter.run(*program);
        assert(false && "Missing input should fail");
    } catch (const InterpreterError& error) {
        assert(std::string(error.what()).find("Invalid or exhausted input") !=
               std::string::npos);
    }

    assert(output.str().empty());
}
