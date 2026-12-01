#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>

int main() {
    NumberNode number(42);

    assert(number.getValue() == 42);

    std::cout << "NumberNode test passed!" << std::endl;

    return 0;
}