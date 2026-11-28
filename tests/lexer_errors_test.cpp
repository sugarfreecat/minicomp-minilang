
#include "../src/lexer/lexer.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    const std::string source =
        "program teste:\n"
        "begin\n"
        "    x = 10 @ 5;\n"
        "end.";

    Lexer lexer(source);

    try {
        lexer.tokenize();

        std::cerr << "FAIL: Expected a lexical error, but none occurred.\n";
        return 1;
    }
    catch (const std::runtime_error& error) {
        const std::string message = error.what();

        std::cout << "Caught lexical error:\n";
        std::cout << message << "\n\n";

        if (message.find("@") == std::string::npos ||
            message.find("line 3") == std::string::npos ||
            message.find("column 12") == std::string::npos) {

            std::cerr << "FAIL: Error message does not contain "
                      << "the expected character or position.\n";
            return 1;
        }

        std::cout << "PASS: Invalid character and position "
                  << "were reported correctly.\n";
        return 0;
    }
}