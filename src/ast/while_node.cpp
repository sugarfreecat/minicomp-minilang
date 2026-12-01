#include "while_node.hpp"

#include <utility>

WhileNode::WhileNode(
    std::unique_ptr<RelationalExpressionNode> condition,
    std::unique_ptr<BlockNode> body
)
    : condition_(std::move(condition)),
      body_(std::move(body)) {
}

const RelationalExpressionNode& WhileNode::getCondition() const {
    return *condition_;
}

const BlockNode& WhileNode::getBody() const {
    return *body_;
}