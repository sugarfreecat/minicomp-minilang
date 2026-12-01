#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>

int main() {
    Lexer lexer(
        "program factorial: begin "
        "n = 5; "
        "factorial = 1; "
        "while n > 0 do begin "
        "factorial = factorial * n; "
        "n = n - 1; "
        "end; "
        "write(factorial); "
        "end."
    );
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);
    interpreter.run(*program);

    assert(output.str() == "120\n");
}
