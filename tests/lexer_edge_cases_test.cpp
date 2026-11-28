
#include "../src/lexer/lexer.hpp"
#include <iostream>
#include <vector>
#include <string>

struct ExpectedToken {
    TokenType type;
    std::string lexeme;
};

bool runTest(
    const std::string& testName,
    const std::string& source,
    const std::vector<ExpectedToken>& expected
) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    if (tokens.size() != expected.size()) {
        std::cerr << "FAIL: " << testName << "\n";
        std::cerr << "Expected " << expected.size()
                  << " tokens, received " << tokens.size() << "\n";
        return false;
    }

    for (std::size_t i = 0; i < expected.size(); i++) {
        if (tokens[i].type != expected[i].type ||
            tokens[i].lexeme != expected[i].lexeme) {

            std::cerr << "FAIL: " << testName
                      << " at token " << i << "\n";
            std::cerr << "Expected lexeme: " << expected[i].lexeme << "\n";
            std::cerr << "Received lexeme: " << tokens[i].lexeme << "\n";
            return false;
        }
    }

    std::cout << "PASS: " << testName << "\n";
    return true;
}

int main() {
    bool allPassed = true;

    // Test 1: Empty source
    allPassed &= runTest(
        "Empty source",
        "",
        {
            {TokenType::EOF_TOKEN, ""}
        }
    );

    // Test 2: Whitespace-only source
    allPassed &= runTest(
        "Whitespace-only source",
        "   \t\n\r\n   ",
        {
            {TokenType::EOF_TOKEN, ""}
        }
    );

    // Test 3: Identifiers, keywords and multi-digit numbers
    allPassed &= runTest(
        "Identifiers and numbers",
        "if ifx while while1 abc123 12345",
        {
            {TokenType::IF, "if"},
            {TokenType::ID, "ifx"},
            {TokenType::WHILE, "while"},
            {TokenType::ID, "while1"},
            {TokenType::ID, "abc123"},
            {TokenType::NUMBER, "12345"},
            {TokenType::EOF_TOKEN, ""}
        }
    );

    // Test 4: Division versus line comment
    allPassed &= runTest(
        "Division and comments",
        "/ // comment\n/",
        {
            {TokenType::DIVIDE, "/"},
            {TokenType::DIVIDE, "/"},
            {TokenType::EOF_TOKEN, ""}
        }
    );

    // Test 5: Consecutive tokens without whitespace
    allPassed &= runTest(
        "Consecutive tokens",
        "+==x",
        {
            {TokenType::PLUS, "+"},
            {TokenType::EQ, "=="},
            {TokenType::ID, "x"},
            {TokenType::EOF_TOKEN, ""}
        }
    );

    if (allPassed) {
        std::cout << "\nPASS: All edge case tests passed.\n";
        return 0;
    }

    std::cout << "\nFAIL: Some edge case tests failed.\n";
    return 1;
}