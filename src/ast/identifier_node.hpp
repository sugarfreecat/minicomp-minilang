
#ifndef IDENTIFIER_NODE_HPP
#define IDENTIFIER_NODE_HPP

#include "expression_node.hpp"

#include <string>

class IdentifierNode : public ExpressionNode {
public:
    explicit IdentifierNode(std::string name);

    const std::string& getName() const;

private:
    std::string name_;
};

#endif
