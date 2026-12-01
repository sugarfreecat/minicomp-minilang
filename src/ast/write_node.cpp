#include "write_node.hpp"

#include <utility>

WriteNode::WriteNode(std::unique_ptr<ExpressionNode> expression)
    : expression_(std::move(expression)) {
}

const ExpressionNode& WriteNode::getExpression() const {
    return *expression_;
}