#include "../../src/ast/relational_expression_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    RelationalExpressionNode expression(
        RelationalOperator::LESS_THAN,
        std::make_unique<NumberNode>(10),
        std::make_unique<NumberNode>(20)
    );

    assert(expression.getOperator() == RelationalOperator::LESS_THAN);

    const ExpressionNode& left = expression.getLeft();
    const ExpressionNode& right = expression.getRight();

    assert(dynamic_cast<const NumberNode*>(&left) != nullptr);
    assert(dynamic_cast<const NumberNode*>(&right) != nullptr);

    const NumberNode& leftNumber = static_cast<const NumberNode&>(left);
    const NumberNode& rightNumber = static_cast<const NumberNode&>(right);

    assert(leftNumber.getValue() == 10);
    assert(rightNumber.getValue() == 20);

    std::cout << "RelationalExpressionNode test passed!" << std::endl;
    return 0;
}
