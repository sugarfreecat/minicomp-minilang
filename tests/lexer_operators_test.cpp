#include "../src/lexer/lexer.hpp"

#include <iostream>
#include <vector>
#include <string>

struct ExpectedToken {
    TokenType type;
    std::string lexeme;
};

int main() {
    const std::string source = "= == + - * / < > ( ) { } ; : , .";

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::vector<ExpectedToken> expected = {
        {TokenType::ASSIGN, "="},
        {TokenType::EQ, "=="},
        {TokenType::PLUS, "+"},
        {TokenType::MINUS, "-"},
        {TokenType::TIMES, "*"},
        {TokenType::DIVIDE, "/"},
        {TokenType::LT, "<"},
        {TokenType::GT, ">"},
        {TokenType::LPAREN, "("},
        {TokenType::RPAREN, ")"},
        {TokenType::LBRACE, "{"},
        {TokenType::RBRACE, "}"},
        {TokenType::SEMICOLON, ";"},
        {TokenType::COLON, ":"},
        {TokenType::COMMA, ","},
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

    std::cout << "PASS: All operators and delimiters were recognized correctly.\n";

    return 0;
}