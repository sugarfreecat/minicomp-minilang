#include "../src/ast/assignment_node.hpp"
#include "../src/ast/binary_expression_node.hpp"
#include "../src/ast/block_node.hpp"
#include "../src/ast/number_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer("program demo: begin result = 10 - 3 - 2 * 4 / 2; end.");
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 1);
    const auto* assignment =
        dynamic_cast<const AssignmentNode*>(statements[0].get());
    assert(assignment != nullptr);

    const auto* subtraction =
        dynamic_cast<const BinaryExpressionNode*>(&assignment->getValue());
    assert(subtraction != nullptr);
    assert(subtraction->getOperator() == BinaryOperator::SUBTRACT);
    const auto* ten = dynamic_cast<const NumberNode*>(&subtraction->getLeft());
    assert(ten != nullptr);
    assert(ten->getValue() == 10);

    const auto* rightSubtraction =
        dynamic_cast<const BinaryExpressionNode*>(&subtraction->getRight());
    assert(rightSubtraction != nullptr);
    assert(rightSubtraction->getOperator() == BinaryOperator::SUBTRACT);
    const auto* three =
        dynamic_cast<const NumberNode*>(&rightSubtraction->getLeft());
    assert(three != nullptr);
    assert(three->getValue() == 3);

    const auto* multiplication =
        dynamic_cast<const BinaryExpressionNode*>(&rightSubtraction->getRight());
    assert(multiplication != nullptr);
    assert(multiplication->getOperator() == BinaryOperator::MULTIPLY);
    const auto* two = dynamic_cast<const NumberNode*>(&multiplication->getLeft());
    assert(two != nullptr);
    assert(two->getValue() == 2);

    const auto* division =
        dynamic_cast<const BinaryExpressionNode*>(&multiplication->getRight());
    assert(division != nullptr);
    assert(division->getOperator() == BinaryOperator::DIVIDE);
    const auto* four = dynamic_cast<const NumberNode*>(&division->getLeft());
    const auto* finalTwo =
        dynamic_cast<const NumberNode*>(&division->getRight());
    assert(four != nullptr);
    assert(finalTwo != nullptr);
    assert(four->getValue() == 4);
    assert(finalTwo->getValue() == 2);

    Lexer groupedLexer(
        "program grouped: begin result = (10 - 3) * (4 + 2); end."
    );
    Parser groupedParser(groupedLexer.tokenize());
    auto groupedProgram = groupedParser.parseProgram();

    const auto& groupedStatements =
        groupedProgram->getBlock().getStatements();
    assert(groupedStatements.size() == 1);
    const auto* groupedAssignment =
        dynamic_cast<const AssignmentNode*>(groupedStatements[0].get());
    assert(groupedAssignment != nullptr);
    const auto* groupedMultiplication =
        dynamic_cast<const BinaryExpressionNode*>(
            &groupedAssignment->getValue()
        );
    assert(groupedMultiplication != nullptr);
    assert(groupedMultiplication->getOperator() == BinaryOperator::MULTIPLY);
    assert(dynamic_cast<const BinaryExpressionNode*>(
               &groupedMultiplication->getLeft()
           ) != nullptr);
    assert(dynamic_cast<const BinaryExpressionNode*>(
               &groupedMultiplication->getRight()
           ) != nullptr);
}
