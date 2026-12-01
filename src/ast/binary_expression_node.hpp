
#ifndef BINARY_EXPRESSION_NODE_HPP
#define BINARY_EXPRESSION_NODE_HPP

#include "expression_node.hpp"

#include <memory>

enum class BinaryOperator {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE
};

class BinaryExpressionNode : public ExpressionNode {
public:
    BinaryExpressionNode(
        BinaryOperator op,
        std::unique_ptr<ExpressionNode> left,
        std::unique_ptr<ExpressionNode> right
    );

    BinaryOperator getOperator() const;

    const ExpressionNode& getLeft() const;
    const ExpressionNode& getRight() const;

private:
    BinaryOperator op_;
    std::unique_ptr<ExpressionNode> left_;
    std::unique_ptr<ExpressionNode> right_;
};

#endif
