#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string source =
        "program teste: begin end.";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    try {
        Parser parser(tokens);
        parser.parseProgram();

        std::cerr << "FAIL: Empty block was accepted.\n";
        return 1;

    } catch (const std::exception& error) {
        std::cout << "PASS: Empty block was rejected.\n";
        std::cout << error.what() << "\n";
    }

    return 0;
}