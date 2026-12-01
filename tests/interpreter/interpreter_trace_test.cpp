#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    const std::string source =
        "program trace: begin "
        "value = 2; "
        "if value > 1 then begin write(value); end; "
        "end.";

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace, InterpreterOptions{true});
    interpreter.run(*program);

    assert(output.str() == "2\n");
    assert(
        trace.str() ==
        "[trace] assign value = 2\n"
        "[trace] if condition = true\n"
        "[trace] write 2\n"
    );
}
