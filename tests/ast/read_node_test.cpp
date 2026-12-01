#include "../../src/ast/read_node.hpp"
#include "../../src/ast/identifier_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    ReadNode read(std::make_unique<IdentifierNode>("contador"));

    const IdentifierNode& identifier = read.getIdentifier();
    assert(identifier.getName() == "contador");

    std::cout << "ReadNode test passed!" << std::endl;
    return 0;
}
