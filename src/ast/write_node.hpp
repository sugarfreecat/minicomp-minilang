#ifndef WRITE_NODE_HPP
#define WRITE_NODE_HPP

#include "statement_node.hpp"
#include "expression_node.hpp"

#include <memory>

class WriteNode : public StatementNode {
public:
    explicit WriteNode(std::unique_ptr<ExpressionNode> expression);

    const ExpressionNode& getExpression() const;

private:
    std::unique_ptr<ExpressionNode> expression_;
};

#endif