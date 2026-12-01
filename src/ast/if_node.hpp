#ifndef IF_NODE_HPP
#define IF_NODE_HPP

#include "statement_node.hpp"
#include "relational_expression_node.hpp"
#include "block_node.hpp"

#include <memory>

class IfNode : public StatementNode {
public:
    IfNode(
        std::unique_ptr<RelationalExpressionNode> condition,
        std::unique_ptr<BlockNode> thenBlock,
        std::unique_ptr<BlockNode> elseBlock = nullptr
    );

    const RelationalExpressionNode& getCondition() const;
    const BlockNode& getThenBlock() const;
    const BlockNode* getElseBlock() const;

private:
    std::unique_ptr<RelationalExpressionNode> condition_;
    std::unique_ptr<BlockNode> thenBlock_;
    std::unique_ptr<BlockNode> elseBlock_;
};

#endif