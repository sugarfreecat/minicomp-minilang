#include "../../src/ast/binary_expression_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto left = std::make_unique<NumberNode>(10);
    auto right = std::make_unique<NumberNode>(5);

    BinaryExpressionNode expression(
        BinaryOperator::ADD,
        std::move(left),
        std::move(right)
    );

    assert(expression.getOperator() == BinaryOperator::ADD);

    const auto& leftNode = expression.getLeft();
    const auto& rightNode = expression.getRight();

    assert(dynamic_cast<const NumberNode*>(&leftNode) != nullptr);
    assert(dynamic_cast<const NumberNode*>(&rightNode) != nullptr);

    const auto& leftNumber = static_cast<const NumberNode&>(leftNode);
    const auto& rightNumber = static_cast<const NumberNode&>(rightNode);

    assert(leftNumber.getValue() == 10);
    assert(rightNumber.getValue() == 5);

    std::cout << "BinaryExpressionNode test passed!" << std::endl;

    return 0;
}