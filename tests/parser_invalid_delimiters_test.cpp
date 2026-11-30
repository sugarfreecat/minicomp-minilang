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
        "program teste: begin "
        "x = (10 + 5; "
        "end.",

        "program teste: begin "
        "if x > 10 then begin write(x); "
        "end."
    };

    for (std::size_t i = 0; i < invalidPrograms.size(); ++i) {
        if (!testProgram(invalidPrograms[i])) {
            std::cerr << "FAIL: Invalid delimiters in case "
                      << i + 1 << " were accepted.\n";
            return 1;
        }

        std::cout << "PASS: Invalid delimiters in case "
                  << i + 1 << " were rejected.\n";
    }

    return 0;
}