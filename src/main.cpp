#include "lexer/lexer.hpp"
#include "parser/parser.hpp"

#include <fstream>
#include <exception>
#include <iostream>
#include <iterator>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: MiniComp <source-file>\n";
        return 2;
    }

    const std::string sourcePath = argv[1];
    std::ifstream sourceFile(sourcePath);

    if (!sourceFile) {
        std::cerr << "Could not open source file '" << sourcePath << "'\n";
        return 1;
    }

    const std::string source(
        (std::istreambuf_iterator<char>(sourceFile)),
        std::istreambuf_iterator<char>()
    );

    if (sourceFile.bad()) {
        std::cerr << "Could not read source file '" << sourcePath << "'\n";
        return 1;
    }

    try {
        Lexer lexer(source);
        Parser parser(lexer.tokenize());
        const auto program = parser.parseProgram();

        std::cout << "Lexical and syntax analysis completed successfully.\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}