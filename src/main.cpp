#include "lexer/lexer.hpp"
#include "parser/parser.hpp"
#include "ast/ast_printer.hpp"
#include "interpreter/interpreter.hpp"

#include <fstream>
#include <exception>
#include <iostream>
#include <iterator>
#include <string>

int main(int argc, char* argv[]) {
    bool traceEnabled = false;
    std::string sourcePath;

    if (argc == 2 && std::string(argv[1]) != "--trace") {
        sourcePath = argv[1];
    } else if (argc == 3 && std::string(argv[1]) == "--trace") {
        traceEnabled = true;
        sourcePath = argv[2];
    } else {
        std::cerr << "Usage: MiniComp [--trace] <source-file>\n";
        return 2;
    }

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
        const auto tokens = lexer.tokenize();
        std::cout << "=== Lexer ===\n"
                  << "[OK] Lexical analysis completed.\n\n";

        Parser parser(tokens);
        const auto program = parser.parseProgram();

        std::cout << "=== Parser ===\n"
                  << "[OK] Syntax analysis completed.\n"
                  << "[OK] Abstract Syntax Tree generated.\n\n"
                  << "=== Abstract Syntax Tree ===\n";
        ASTPrinter::print(*program, std::cout);

        std::cout << "\nAnalysis completed successfully.\n\n"
                  << "=== Program output ===\n";
        std::cout.flush();

        Interpreter interpreter(
            std::cin,
            std::cout,
            std::cerr,
            InterpreterOptions{traceEnabled}
        );
        interpreter.run(*program);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}