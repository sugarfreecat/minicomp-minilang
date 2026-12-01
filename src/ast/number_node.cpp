
#include "number_node.hpp"

NumberNode::NumberNode(int value)
    : value_(value) {
}

int NumberNode::getValue() const {
    return value_;
}
