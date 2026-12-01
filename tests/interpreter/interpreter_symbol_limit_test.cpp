#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    std::string source = "program symbols: begin ";
    for (char name = 'a'; name <= 'z'; ++name) {
        source += "write(";
        source += name;
        source += "); ";
    }
    source += "write(extra); end.";

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream input;
    std::ostringstream output;
    std::ostringstream trace;
    Interpreter interpreter(input, output, trace);

    try {
        interpreter.run(*program);
        assert(false && "The 27th variable should fail");
    } catch (const InterpreterError& error) {
        assert(std::string(error.what()).find("Maximum number of variables") !=
               std::string::npos);
    }

    assert(output.str().size() == 52);
}
