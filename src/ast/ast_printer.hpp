#ifndef AST_PRINTER_HPP
#define AST_PRINTER_HPP

#include "ast_node.hpp"

#include <iosfwd>

class ASTPrinter {
public:
    static void print(const ASTNode& root, std::ostream& output);
};

#endif
