
#include "../src/lexer/lexer.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

bool runErrorTest(
    const std::string& testName,
    const std::string& source,
    const std::string& expectedError
) {
    Lexer lexer(source);

    try {
        lexer.tokenize();

        std::cerr << "FAIL: " << testName
                  << " - expected an error, but none occurred.\n";
        return false;
    }
    catch (const std::runtime_error& error) {
        std::string message = error.what();

        if (message.find(expectedError) == std::string::npos) {
            std::cerr << "FAIL: " << testName << "\n";
            std::cerr << "Expected error containing: "
                      << expectedError << "\n";
            std::cerr << "Received: " << message << "\n";
            return false;
        }

        std::cout << "PASS: " << testName << "\n";
        return true;
    }
}

int main() {
    bool allPassed = true;

    // Test 1: Invalid symbol
    allPassed &= runErrorTest(
        "Invalid symbol",
        "@",
        "Unexpected character '@' at line 1, column 1"
    );

    // Test 2: Uppercase character
    allPassed &= runErrorTest(
        "Uppercase character",
        "Program",
        "Unexpected character 'P' at line 1, column 1"
    );

    // Test 3: Invalid character after multiple lines
    allPassed &= runErrorTest(
        "Invalid character position",
        "program teste:\n"
        "begin\n"
        "    x = 10 @ 5;\n"
        "end.",
        "Unexpected character '@' at line 3, column 12"
    );

    if (allPassed) {
        std::cout << "\nPASS: All lexical error tests passed.\n";
        return 0;
    }

    std::cout << "\nFAIL: Some lexical error tests failed.\n";
    return 1;
}