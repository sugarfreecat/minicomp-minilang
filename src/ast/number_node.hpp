
#ifndef NUMBER_NODE_HPP
#define NUMBER_NODE_HPP

#include "expression_node.hpp"

class NumberNode : public ExpressionNode {
public:
    explicit NumberNode(int value);

    int getValue() const;

private:
    int value_;
};

#endif
