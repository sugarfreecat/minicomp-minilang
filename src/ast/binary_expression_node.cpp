
#include "binary_expression_node.hpp"

#include <utility>

BinaryExpressionNode::BinaryExpressionNode(
    BinaryOperator op,
    std::unique_ptr<ExpressionNode> left,
    std::unique_ptr<ExpressionNode> right
)
    : op_(op),
      left_(std::move(left)),
      right_(std::move(right)) {
}

BinaryOperator BinaryExpressionNode::getOperator() const {
    return op_;
}

const ExpressionNode& BinaryExpressionNode::getLeft() const {
    return *left_;
}

const ExpressionNode& BinaryExpressionNode::getRight() const {
    return *right_;
}
