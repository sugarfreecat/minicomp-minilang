
#include "identifier_node.hpp"

#include <utility>

IdentifierNode::IdentifierNode(std::string name)
    : name_(std::move(name)) {
}

const std::string& IdentifierNode::getName() const {
    return name_;
}
