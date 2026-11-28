
#include "../src/lexer/lexer.hpp"
#include <iostream>
#include <vector>
#include <string>

struct ExpectedToken {
    TokenType type;
    std::string lexeme;
};

int main() {
    const std::string source =
        "  program\t teste:\n"
        "// comment at the beginning\n"
        "begin\r\n"
        "x = 10; // inline comment\n"
        "write(x);\n"
        "end.";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::vector<ExpectedToken> expected = {
        {TokenType::PROGRAM, "program"},
        {TokenType::ID, "teste"},
        {TokenType::COLON, ":"},
        {TokenType::BEGIN, "begin"},
        {TokenType::ID, "x"},
        {TokenType::ASSIGN, "="},
        {TokenType::NUMBER, "10"},
        {TokenType::SEMICOLON, ";"},
        {TokenType::WRITE, "write"},
        {TokenType::LPAREN, "("},
        {TokenType::ID, "x"},
        {TokenType::RPAREN, ")"},
        {TokenType::SEMICOLON, ";"},
        {TokenType::END, "end"},
        {TokenType::DOT, "."},
        {TokenType::EOF_TOKEN, ""}
    };

    if (tokens.size() != expected.size()) {
        std::cerr << "FAIL: Token count mismatch.\n";
        std::cerr << "Expected: " << expected.size() << "\n";
        std::cerr << "Received: " << tokens.size() << "\n";
        return 1;
    }

    for (std::size_t i = 0; i < expected.size(); i++) {
        if (tokens[i].type != expected[i].type ||
            tokens[i].lexeme != expected[i].lexeme) {

            std::cerr << "FAIL at token " << i << "\n";
            std::cerr << "Expected lexeme: " << expected[i].lexeme << "\n";
            std::cerr << "Received lexeme: " << tokens[i].lexeme << "\n";
            return 1;
        }
    }

    std::cout << "PASS: Whitespace and comments were ignored correctly.\n";
    return 0;
}