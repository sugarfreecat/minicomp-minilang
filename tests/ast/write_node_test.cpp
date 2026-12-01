#include "../../src/ast/write_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    WriteNode write(std::make_unique<NumberNode>(42));

    const ExpressionNode& expression = write.getExpression();
    assert(dynamic_cast<const NumberNode*>(&expression) != nullptr);

    const NumberNode& number = static_cast<const NumberNode&>(expression);
    assert(number.getValue() == 42);

    std::cout << "WriteNode test passed!" << std::endl;
    return 0;
}
