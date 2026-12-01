#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    const std::string source =
        "program arithmetic: begin "
        "write(uninitialized); "
        "a = 2 + 3 * 4; "
        "write(a); "
        "b = (2 + 3) * 4; "
        "write(b); "
        "c = 20 - 6 / 2; "
        "write(c); "
        "d = 9 / 2; "
        "write(d); "
        "end.";

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);
    interpreter.run(*program);

    assert(output.str() == "0\n14\n20\n17\n4\n");
    assert(trace.str().empty());
}
