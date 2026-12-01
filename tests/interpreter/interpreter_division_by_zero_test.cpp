#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    Lexer lexer(
        "program division: begin "
        "write(7); "
        "write(10 / 0); "
        "write(99); "
        "end."
    );
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);

    try {
        interpreter.run(*program);
        assert(false && "Division by zero should fail");
    } catch (const InterpreterError& error) {
        assert(std::string(error.what()) == "Division by zero");
    }

    assert(output.str() == "7\n");
}
