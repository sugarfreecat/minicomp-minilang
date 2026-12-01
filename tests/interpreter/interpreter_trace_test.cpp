#include "../../src/interpreter/interpreter.hpp"
#include "../../src/lexer/lexer.hpp"
#include "../../src/parser/parser.hpp"

#include <cassert>
#include <sstream>
#include <string>

int main() {
    const std::string source =
        "program trace: begin "
        "read(value); "
        "while value < 2 do begin "
        "value = value + 1; "
        "end; "
        "if value == 2 then begin "
        "write(value); "
        "end else begin "
        "write(99); "
        "end; "
        "if value < 2 then begin "
        "write(88); "
        "end else begin "
        "write(value); "
        "end; "
        "end.";

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    const auto program = parser.parseProgram();

    std::istringstream normalInput("0");
    std::ostringstream normalOutput;
    std::ostringstream normalTrace;
    Interpreter normalInterpreter(normalInput, normalOutput, normalTrace);
    normalInterpreter.run(*program);

    assert(normalOutput.str() == "2\n2\n");
    assert(normalTrace.str().empty());

    std::istringstream tracedInput("0");
    std::ostringstream tracedOutput;
    std::ostringstream trace;
    Interpreter tracedInterpreter(
        tracedInput,
        tracedOutput,
        trace,
        InterpreterOptions{true}
    );
    tracedInterpreter.run(*program);

    assert(tracedOutput.str() == normalOutput.str());
    assert(
        trace.str() ==
        "[trace] read value = 0\n"
        "[trace] while iteration 1 condition = true\n"
        "[trace] assign value = 1\n"
        "[trace] while iteration 2 condition = true\n"
        "[trace] assign value = 2\n"
        "[trace] while condition = false\n"
        "[trace] if condition = true\n"
        "[trace] write 2\n"
        "[trace] if condition = false\n"
        "[trace] write 2\n"
    );
}
