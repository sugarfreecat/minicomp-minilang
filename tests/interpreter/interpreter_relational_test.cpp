#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    const std::string source =
        "program relations: begin "
        "value = 5; "
        "if value == 5 then begin write(1); end else begin write(0); end; "
        "if value < 5 then begin write(0); end else begin write(2); end; "
        "if value > 5 then begin write(0); end else begin write(3); end; "
        "if value < 6 then begin write(4); end; "
        "end.";

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);
    interpreter.run(*program);

    assert(output.str() == "1\n2\n3\n4\n");
}
