#ifndef PROGRAM_NODE_HPP
#define PROGRAM_NODE_HPP

#include "ast_node.hpp"

#include <memory>

class BlockNode;

class ProgramNode : public ASTNode {
public:
    explicit ProgramNode(std::unique_ptr<BlockNode> block);
    ~ProgramNode() override;

    const BlockNode& getBlock() const;

private:
    std::unique_ptr<BlockNode> block_;
};

#endif