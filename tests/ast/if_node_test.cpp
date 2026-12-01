#include "../../src/ast/if_node.hpp"
#include "../../src/ast/block_node.hpp"
#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/write_node.hpp"
#include "../../src/ast/identifier_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto thenBlock = std::make_unique<BlockNode>();
    thenBlock->addStatement(std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>("contador"),
        std::make_unique<NumberNode>(10)
    ));

    auto elseBlock = std::make_unique<BlockNode>();
    elseBlock->addStatement(std::make_unique<WriteNode>(
        std::make_unique<NumberNode>(42)
    ));

    IfNode ifWithElse(
        std::make_unique<RelationalExpressionNode>(
            RelationalOperator::LESS_THAN,
            std::make_unique<NumberNode>(10),
            std::make_unique<NumberNode>(20)
        ),
        std::move(thenBlock),
        std::move(elseBlock)
    );

    const RelationalExpressionNode& condition = ifWithElse.getCondition();
    assert(condition.getOperator() == RelationalOperator::LESS_THAN);
    assert(dynamic_cast<const NumberNode*>(&condition.getLeft()) != nullptr);
    assert(dynamic_cast<const NumberNode*>(&condition.getRight()) != nullptr);
    assert(static_cast<const NumberNode&>(condition.getLeft()).getValue() == 10);
    assert(static_cast<const NumberNode&>(condition.getRight()).getValue() == 20);

    const BlockNode& storedThen = ifWithElse.getThenBlock();
    assert(storedThen.getStatements().size() == 1);
    const AssignmentNode* thenAssignment =
        dynamic_cast<const AssignmentNode*>(storedThen.getStatements()[0].get());
    assert(thenAssignment != nullptr);
    assert(thenAssignment->getTarget().getName() == "contador");

    const BlockNode* storedElse = ifWithElse.getElseBlock();
    assert(storedElse != nullptr);
    assert(storedElse->getStatements().size() == 1);
    const WriteNode* elseWrite =
        dynamic_cast<const WriteNode*>(storedElse->getStatements()[0].get());
    assert(elseWrite != nullptr);
    const NumberNode* elseNumber =
        dynamic_cast<const NumberNode*>(&elseWrite->getExpression());
    assert(elseNumber != nullptr);
    assert(elseNumber->getValue() == 42);

    auto noElseThen = std::make_unique<BlockNode>();
    noElseThen->addStatement(std::make_unique<WriteNode>(
        std::make_unique<NumberNode>(7)
    ));

    IfNode ifWithoutElse(
        std::make_unique<RelationalExpressionNode>(
            RelationalOperator::GREATER_THAN,
            std::make_unique<NumberNode>(30),
            std::make_unique<NumberNode>(20)
        ),
        std::move(noElseThen)
    );

    assert(ifWithoutElse.getElseBlock() == nullptr);
    assert(ifWithoutElse.getThenBlock().getStatements().size() == 1);
    const WriteNode* noElseWrite =
        dynamic_cast<const WriteNode*>(
            ifWithoutElse.getThenBlock().getStatements()[0].get()
        );
    assert(noElseWrite != nullptr);
    const NumberNode* noElseNumber =
        dynamic_cast<const NumberNode*>(&noElseWrite->getExpression());
    assert(noElseNumber != nullptr);
    assert(noElseNumber->getValue() == 7);

    std::cout << "IfNode test passed!" << std::endl;
    return 0;
}
