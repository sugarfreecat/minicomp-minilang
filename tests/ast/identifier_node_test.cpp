#include "../../src/ast/identifier_node.hpp"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    IdentifierNode identifier("contador");

    assert(identifier.getName() == "contador");

    std::cout << "IdentifierNode test passed!" << std::endl;

    return 0;
}