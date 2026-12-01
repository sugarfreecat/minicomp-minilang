#include "assignment_node.hpp"

#include <utility>

AssignmentNode::AssignmentNode(
    std::unique_ptr<IdentifierNode> target,
    std::unique_ptr<ExpressionNode> value
)
    : target_(std::move(target)),
      value_(std::move(value)) {
}

const IdentifierNode& AssignmentNode::getTarget() const {
    return *target_;
}

const ExpressionNode& AssignmentNode::getValue() const {
    return *value_;
}