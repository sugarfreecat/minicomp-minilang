#ifndef EXPRESSION_NODE_HPP
#define EXPRESSION_NODE_HPP

#include "ast_node.hpp"

class ExpressionNode : public ASTNode {
public:
    ~ExpressionNode() override = default;
};

#endif