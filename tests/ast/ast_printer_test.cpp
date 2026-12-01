#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/ast_printer.hpp"
#include "../../src/ast/binary_expression_node.hpp"
#include "../../src/ast/block_node.hpp"
#include "../../src/ast/identifier_node.hpp"
#include "../../src/ast/if_node.hpp"
#include "../../src/ast/number_node.hpp"
#include "../../src/ast/program_node.hpp"
#include "../../src/ast/read_node.hpp"
#include "../../src/ast/relational_expression_node.hpp"
#include "../../src/ast/write_node.hpp"

#include <cassert>
#include <memory>
#include <sstream>
#include <string>

int main() {
    auto rootBlock = std::make_unique<BlockNode>();
    rootBlock->addStatement(std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>("total"),
        std::make_unique<BinaryExpressionNode>(
            BinaryOperator::ADD,
            std::make_unique<IdentifierNode>("value"),
            std::make_unique<NumberNode>(10)
        )
    ));

    auto thenBlock = std::make_unique<BlockNode>();
    thenBlock->addStatement(std::make_unique<WriteNode>(
        std::make_unique<IdentifierNode>("total")
    ));

    auto elseBlock = std::make_unique<BlockNode>();
    elseBlock->addStatement(std::make_unique<ReadNode>(
        std::make_unique<IdentifierNode>("fallback")
    ));

    rootBlock->addStatement(std::make_unique<IfNode>(
        std::make_unique<RelationalExpressionNode>(
            RelationalOperator::GREATER_THAN,
            std::make_unique<IdentifierNode>("total"),
            std::make_unique<NumberNode>(0)
        ),
        std::move(thenBlock),
        std::move(elseBlock)
    ));

    ProgramNode program(std::move(rootBlock));
    std::ostringstream output;
    ASTPrinter::print(program, output);

    const std::string expected =
        "Program\n"
        "`-- Block\n"
        "    |-- Assignment\n"
        "    |   |-- Target: Identifier: total\n"
        "    |   `-- Value: BinaryExpression: Add\n"
        "    |       |-- Left: Identifier: value\n"
        "    |       `-- Right: Number: 10\n"
        "    `-- If\n"
        "        |-- Condition: RelationalExpression: GreaterThan\n"
        "        |   |-- Left: Identifier: total\n"
        "        |   `-- Right: Number: 0\n"
        "        |-- Then: Block\n"
        "        |   `-- Write\n"
        "        |       `-- Expression: Identifier: total\n"
        "        `-- Else: Block\n"
        "            `-- Read\n"
        "                `-- Identifier: fallback\n";

    assert(output.str() == expected);
}
