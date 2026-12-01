#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>

int main() {
    Lexer lexer(
        "program readvalues: begin "
        "read(first); "
        "read(second); "
        "write(first + second); "
        "end."
    );
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input("5 3");
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);
    interpreter.run(*program);

    assert(output.str() == "8\n");
}
