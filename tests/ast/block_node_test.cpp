#include "../../src/ast/block_node.hpp"
#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/write_node.hpp"
#include "../../src/ast/identifier_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    BlockNode block;

    block.addStatement(std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>("contador"),
        std::make_unique<NumberNode>(10)
    ));
    block.addStatement(std::make_unique<WriteNode>(
        std::make_unique<NumberNode>(42)
    ));

    const std::vector<std::unique_ptr<StatementNode>>& statements =
        block.getStatements();

    assert(statements.size() == 2);

    const AssignmentNode* assignment =
        dynamic_cast<const AssignmentNode*>(statements[0].get());
    assert(assignment != nullptr);
    assert(assignment->getTarget().getName() == "contador");

    const ExpressionNode& assignedValue = assignment->getValue();
    const NumberNode* assignedNumber =
        dynamic_cast<const NumberNode*>(&assignedValue);
    assert(assignedNumber != nullptr);
    assert(assignedNumber->getValue() == 10);

    const WriteNode* write =
        dynamic_cast<const WriteNode*>(statements[1].get());
    assert(write != nullptr);

    const ExpressionNode& writtenValue = write->getExpression();
    const NumberNode* writtenNumber =
        dynamic_cast<const NumberNode*>(&writtenValue);
    assert(writtenNumber != nullptr);
    assert(writtenNumber->getValue() == 42);

    std::cout << "BlockNode test passed!" << std::endl;
    return 0;
}
