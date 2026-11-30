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

        return true;

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return false;
    }
}

int main() {
    const std::vector<std::string> operators = {
        "==",
        "<",
        ">"
    };

    for (const std::string& op : operators) {
        const std::string source =
            "program teste: begin "
            "if x " + op + " 10 then begin "
            "write(x); "
            "end; "
            "end.";

        if (!testProgram(source)) {
            std::cerr << "FAIL: Operator " << op << " was rejected.\n";
            return 1;
        }

        std::cout << "PASS: Operator " << op << " was recognized.\n";
    }

    return 0;
}