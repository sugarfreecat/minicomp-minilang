#include "read_node.hpp"

#include <utility>

ReadNode::ReadNode(std::unique_ptr<IdentifierNode> identifier)
    : identifier_(std::move(identifier)) {
}

const IdentifierNode& ReadNode::getIdentifier() const {
    return *identifier_;
}