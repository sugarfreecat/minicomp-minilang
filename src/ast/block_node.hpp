#ifndef BLOCK_NODE_HPP
#define BLOCK_NODE_HPP

#include "ast_node.hpp"
#include "statement_node.hpp"

#include <memory>
#include <vector>

class BlockNode : public ASTNode {
public:
    BlockNode() = default;

    void addStatement(std::unique_ptr<StatementNode> statement);

    const std::vector<std::unique_ptr<StatementNode>>& getStatements() const;

private:
    std::vector<std::unique_ptr<StatementNode>> statements_;
};

#endif