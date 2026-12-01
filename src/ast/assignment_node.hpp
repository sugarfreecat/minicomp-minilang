#ifndef ASSIGNMENT_NODE_HPP
#define ASSIGNMENT_NODE_HPP

#include "statement_node.hpp"
#include "identifier_node.hpp"
#include "expression_node.hpp"

#include <memory>

class AssignmentNode : public StatementNode {
public:
    AssignmentNode(
        std::unique_ptr<IdentifierNode> target,
        std::unique_ptr<ExpressionNode> value
    );

    const IdentifierNode& getTarget() const;
    const ExpressionNode& getValue() const;

private:
    std::unique_ptr<IdentifierNode> target_;
    std::unique_ptr<ExpressionNode> value_;
};

#endif