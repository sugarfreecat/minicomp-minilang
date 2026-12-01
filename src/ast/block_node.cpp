#include "block_node.hpp"

void BlockNode::addStatement(std::unique_ptr<StatementNode> statement) {
    statements_.push_back(std::move(statement));
}

const std::vector<std::unique_ptr<StatementNode>>& BlockNode::getStatements() const {
    return statements_;
}