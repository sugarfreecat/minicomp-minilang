#include "if_node.hpp"

#include <utility>

IfNode::IfNode(
    std::unique_ptr<RelationalExpressionNode> condition,
    std::unique_ptr<BlockNode> thenBlock,
    std::unique_ptr<BlockNode> elseBlock
)
    : condition_(std::move(condition)),
      thenBlock_(std::move(thenBlock)),
      elseBlock_(std::move(elseBlock)) {
}

const RelationalExpressionNode& IfNode::getCondition() const {
    return *condition_;
}

const BlockNode& IfNode::getThenBlock() const {
    return *thenBlock_;
}

const BlockNode* IfNode::getElseBlock() const {
    return elseBlock_.get();
}