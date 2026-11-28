
#include "../src/lexer/lexer.hpp"
#include <iostream>
#include <vector>
#include <string>

struct ExpectedToken {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

int main() {
    const std::string source =
        "program teste:\n"
        "begin\n"
        "    x = 10;\n"
        "    write(x);\n"
        "end.";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::vector<ExpectedToken> expected = {
        {TokenType::PROGRAM, "program", 1, 1},
        {TokenType::ID, "teste", 1, 9},
        {TokenType::COLON, ":", 1, 14},
        {TokenType::BEGIN, "begin", 2, 1},
        {TokenType::ID, "x", 3, 5},
        {TokenType::ASSIGN, "=", 3, 7},
        {TokenType::NUMBER, "10", 3, 9},
        {TokenType::SEMICOLON, ";", 3, 11},
        {TokenType::WRITE, "write", 4, 5},
        {TokenType::LPAREN, "(", 4, 10},
        {TokenType::ID, "x", 4, 11},
        {TokenType::RPAREN, ")", 4, 12},
        {TokenType::SEMICOLON, ";", 4, 13},
        {TokenType::END, "end", 5, 1},
        {TokenType::DOT, ".", 5, 4},
        {TokenType::EOF_TOKEN, "", 5, 5}
    };

    if (tokens.size() != expected.size()) {
        std::cerr << "FAIL: Token count mismatch.\n";
        std::cerr << "Expected: " << expected.size() << "\n";
        std::cerr << "Received: " << tokens.size() << "\n";
        return 1;
    }

    for (std::size_t i = 0; i < expected.size(); i++) {
        if (tokens[i].type != expected[i].type ||
            tokens[i].lexeme != expected[i].lexeme ||
            tokens[i].line != expected[i].line ||
            tokens[i].column != expected[i].column) {

            std::cerr << "FAIL at token " << i << "\n";
            std::cerr << "Expected: " << expected[i].lexeme
                      << " at " << expected[i].line
                      << ":" << expected[i].column << "\n";

            std::cerr << "Received: " << tokens[i].lexeme
                      << " at " << tokens[i].line
                      << ":" << tokens[i].column << "\n";

            return 1;
        }
    }

    std::cout << "PASS: Token positions were recorded correctly.\n";
    return 0;
}