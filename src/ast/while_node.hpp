#ifndef WHILE_NODE_HPP
#define WHILE_NODE_HPP

#include "statement_node.hpp"
#include "relational_expression_node.hpp"
#include "block_node.hpp"

#include <memory>

class WhileNode : public StatementNode {
public:
    WhileNode(
        std::unique_ptr<RelationalExpressionNode> condition,
        std::unique_ptr<BlockNode> body
    );

    const RelationalExpressionNode& getCondition() const;
    const BlockNode& getBody() const;

private:
    std::unique_ptr<RelationalExpressionNode> condition_;
    std::unique_ptr<BlockNode> body_;
};

#endif