#include "../../src/ast/ast_printer.hpp"
#include "../../src/ast/block_node.hpp"
#include "../../src/ast/if_node.hpp"
#include "../../src/ast/number_node.hpp"
#include "../../src/ast/program_node.hpp"
#include "../../src/ast/relational_expression_node.hpp"

#include <cassert>
#include <memory>
#include <sstream>
#include <string>

int main() {
    auto rootBlock = std::make_unique<BlockNode>();
    rootBlock->addStatement(std::make_unique<IfNode>(
        std::make_unique<RelationalExpressionNode>(
            RelationalOperator::EQUAL,
            std::make_unique<NumberNode>(1),
            std::make_unique<NumberNode>(1)
        ),
        std::make_unique<BlockNode>()
    ));

    ProgramNode program(std::move(rootBlock));
    std::ostringstream output;
    ASTPrinter::print(program, output);

    const std::string expected =
        "Program\n"
        "`-- Block\n"
        "    `-- If\n"
        "        |-- Condition: RelationalExpression: Equal\n"
        "        |   |-- Left: Number: 1\n"
        "        |   `-- Right: Number: 1\n"
        "        `-- Then: Block\n";

    assert(output.str() == expected);
}
