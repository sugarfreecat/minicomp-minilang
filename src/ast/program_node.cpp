#include "program_node.hpp"
#include "block_node.hpp"

#include <utility>

ProgramNode::ProgramNode(std::unique_ptr<BlockNode> block)
    : block_(std::move(block)) {
}

const BlockNode& ProgramNode::getBlock() const {
    return *block_;
}