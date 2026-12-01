#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    Lexer lexer("program negative: begin write(0 - 1); end.");
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);

    try {
        interpreter.run(*program);
        assert(false && "Negative result should fail");
    } catch (const InterpreterError& error) {
        assert(std::string(error.what()).find("outside the supported range") !=
               std::string::npos);
    }

    assert(output.str().empty());
}
