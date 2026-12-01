#ifndef RELATIONAL_EXPRESSION_NODE_HPP
#define RELATIONAL_EXPRESSION_NODE_HPP

#include "expression_node.hpp"

#include <memory>

enum class RelationalOperator {
    EQUAL,
    LESS_THAN,
    GREATER_THAN
};

class RelationalExpressionNode : public ASTNode {
public:
    RelationalExpressionNode(
        RelationalOperator op,
        std::unique_ptr<ExpressionNode> left,
        std::unique_ptr<ExpressionNode> right
    );

    RelationalOperator getOperator() const;

    const ExpressionNode& getLeft() const;
    const ExpressionNode& getRight() const;

private:
    RelationalOperator op_;
    std::unique_ptr<ExpressionNode> left_;
    std::unique_ptr<ExpressionNode> right_;
};

#endif