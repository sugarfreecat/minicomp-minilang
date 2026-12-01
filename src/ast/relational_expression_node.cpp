#include "relational_expression_node.hpp"

#include <utility>

RelationalExpressionNode::RelationalExpressionNode(
    RelationalOperator op,
    std::unique_ptr<ExpressionNode> left,
    std::unique_ptr<ExpressionNode> right
)
    : op_(op),
      left_(std::move(left)),
      right_(std::move(right)) {
}

RelationalOperator RelationalExpressionNode::getOperator() const {
    return op_;
}

const ExpressionNode& RelationalExpressionNode::getLeft() const {
    return *left_;
}

const ExpressionNode& RelationalExpressionNode::getRight() const {
    return *right_;
}