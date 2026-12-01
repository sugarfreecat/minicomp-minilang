#ifndef STATEMENT_NODE_HPP
#define STATEMENT_NODE_HPP

#include "ast_node.hpp"

class StatementNode : public ASTNode {
public:
    ~StatementNode() override = default;
};

#endif