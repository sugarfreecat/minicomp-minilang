#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>

int main() {
    Lexer lexer(
        "program assignment: begin "
        "value = 2; "
        "value = value * 3; "
        "write(value); "
        "end."
    );
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);
    interpreter.run(*program);

    assert(output.str() == "6\n");
}
