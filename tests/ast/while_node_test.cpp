#include "../../src/ast/while_node.hpp"
#include "../../src/ast/block_node.hpp"
#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/identifier_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto body = std::make_unique<BlockNode>();
    body->addStatement(std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>("contador"),
        std::make_unique<NumberNode>(10)
    ));

    WhileNode loop(
        std::make_unique<RelationalExpressionNode>(
            RelationalOperator::LESS_THAN,
            std::make_unique<IdentifierNode>("contador"),
            std::make_unique<NumberNode>(10)
        ),
        std::move(body)
    );

    const RelationalExpressionNode& condition = loop.getCondition();
    assert(condition.getOperator() == RelationalOperator::LESS_THAN);

    const IdentifierNode* left =
        dynamic_cast<const IdentifierNode*>(&condition.getLeft());
    const NumberNode* right =
        dynamic_cast<const NumberNode*>(&condition.getRight());
    assert(left != nullptr);
    assert(right != nullptr);
    assert(left->getName() == "contador");
    assert(right->getValue() == 10);

    const BlockNode& storedBody = loop.getBody();
    assert(storedBody.getStatements().size() == 1);

    const AssignmentNode* assignment =
        dynamic_cast<const AssignmentNode*>(storedBody.getStatements()[0].get());
    assert(assignment != nullptr);
    assert(assignment->getTarget().getName() == "contador");

    const NumberNode* assignedValue =
        dynamic_cast<const NumberNode*>(&assignment->getValue());
    assert(assignedValue != nullptr);
    assert(assignedValue->getValue() == 10);

    std::cout << "WhileNode test passed!" << std::endl;
    return 0;
}
