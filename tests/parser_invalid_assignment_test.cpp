#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string source =
        "program teste: begin "
        "x 10; "
        "end.";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    try {
        Parser parser(tokens);
        parser.parseProgram();

        std::cerr << "FAIL: Invalid assignment was accepted.\n";
        return 1;

    } catch (const std::exception& error) {
        std::cout << "PASS: Invalid assignment was rejected.\n";
        std::cout << error.what() << "\n";
    }

    return 0;
}