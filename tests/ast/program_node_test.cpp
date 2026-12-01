#include "../../src/ast/program_node.hpp"
#include "../../src/ast/block_node.hpp"
#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/write_node.hpp"
#include "../../src/ast/identifier_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto block = std::make_unique<BlockNode>();
    block->addStatement(std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>("contador"),
        std::make_unique<NumberNode>(10)
    ));
    block->addStatement(std::make_unique<WriteNode>(
        std::make_unique<NumberNode>(42)
    ));

    ProgramNode program(std::move(block));

    const BlockNode& storedBlock = program.getBlock();
    assert(storedBlock.getStatements().size() == 2);

    const AssignmentNode* assignment =
        dynamic_cast<const AssignmentNode*>(storedBlock.getStatements()[0].get());
    assert(assignment != nullptr);
    assert(assignment->getTarget().getName() == "contador");

    const NumberNode* value =
        dynamic_cast<const NumberNode*>(&assignment->getValue());
    assert(value != nullptr);
    assert(value->getValue() == 10);

    std::cout << "ProgramNode test passed!" << std::endl;
    return 0;
}
