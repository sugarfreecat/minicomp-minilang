#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string source =
        "program teste: begin "
        "read(x); "
        "y = x + 10; "
        "if y > 10 then begin "
        "write(y); "
        "end else begin "
        "write(0); "
        "end; "
        "while x < 10 do begin "
        "x = x + 1; "
        "end; "
        "z = (x + y) * 2 - 5 / 2; "
        "end.";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    try {
        Parser parser(tokens);
        parser.parseProgram();

        std::cout << "PASS: Full program was parsed successfully.\n";

    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << "\n";
        return 1;
    }

    return 0;
}