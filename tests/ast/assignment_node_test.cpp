
#include "../../src/ast/assignment_node.hpp"
#include "../../src/ast/number_node.hpp"

#include <cassert>
#include <iostream>
#include <memory>

int main() {
    auto target = std::make_unique<IdentifierNode>("contador");
    auto value = std::make_unique<NumberNode>(10);

    AssignmentNode assignment(
        std::move(target),
        std::move(value)
    );

    assert(assignment.getTarget().getName() == "contador");

    const auto& valueNode = assignment.getValue();

    assert(dynamic_cast<const NumberNode*>(&valueNode) != nullptr);

    const auto& number = static_cast<const NumberNode&>(valueNode);

    assert(number.getValue() == 10);

    std::cout << "AssignmentNode test passed!" << std::endl;

    return 0;
}
