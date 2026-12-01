#include "../src/ast/block_node.hpp"
#include "../src/ast/binary_expression_node.hpp"
#include "../src/ast/identifier_node.hpp"
#include "../src/ast/read_node.hpp"
#include "../src/ast/write_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer("program demo: begin read(value); write(value + 1); end.");
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 2);

    const auto* read = dynamic_cast<const ReadNode*>(statements[0].get());
    assert(read != nullptr);
    assert(read->getIdentifier().getName() == "value");

    const auto* write = dynamic_cast<const WriteNode*>(statements[1].get());
    assert(write != nullptr);
    const auto* addition =
        dynamic_cast<const BinaryExpressionNode*>(&write->getExpression());
    assert(addition != nullptr);
    assert(addition->getOperator() == BinaryOperator::ADD);
    const auto* identifier =
        dynamic_cast<const IdentifierNode*>(&addition->getLeft());
    assert(identifier != nullptr);
    assert(identifier->getName() == "value");
}
