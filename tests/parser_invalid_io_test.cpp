#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

bool testProgram(const std::string& source) {
    try {
        Lexer lexer(source);
        std::vector<Token> tokens = lexer.tokenize();

        Parser parser(tokens);
        parser.parseProgram();

        return false;

    } catch (const std::exception&) {
        return true;
    }
}

int main() {
    const std::vector<std::string> invalidPrograms = {
        "program teste: begin read x); end.",
        "program teste: begin write(x; end."
    };

    for (std::size_t i = 0; i < invalidPrograms.size(); ++i) {
        if (!testProgram(invalidPrograms[i])) {
            std::cerr << "FAIL: Invalid I/O command "
                      << i + 1 << " was accepted.\n";
            return 1;
        }

        std::cout << "PASS: Invalid I/O command "
                  << i + 1 << " was rejected.\n";
    }

    return 0;
}