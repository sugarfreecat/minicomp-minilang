#include "../src/ast/assignment_node.hpp"
#include "../src/ast/binary_expression_node.hpp"
#include "../src/ast/block_node.hpp"
#include "../src/ast/identifier_node.hpp"
#include "../src/ast/number_node.hpp"
#include "../src/ast/while_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer(
        "program demo: begin "
        "while count > 0 do begin count = count - 1; end; "
        "end."
    );
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 1);

    const auto* loop = dynamic_cast<const WhileNode*>(statements[0].get());
    assert(loop != nullptr);
    assert(loop->getCondition().getOperator() ==
           RelationalOperator::GREATER_THAN);
    const auto* conditionIdentifier =
        dynamic_cast<const IdentifierNode*>(&loop->getCondition().getLeft());
    const auto* conditionNumber =
        dynamic_cast<const NumberNode*>(&loop->getCondition().getRight());
    assert(conditionIdentifier != nullptr);
    assert(conditionIdentifier->getName() == "count");
    assert(conditionNumber != nullptr);
    assert(conditionNumber->getValue() == 0);

    const auto& bodyStatements = loop->getBody().getStatements();
    assert(bodyStatements.size() == 1);
    const auto* assignment =
        dynamic_cast<const AssignmentNode*>(bodyStatements[0].get());
    assert(assignment != nullptr);
    const auto* subtraction =
        dynamic_cast<const BinaryExpressionNode*>(&assignment->getValue());
    assert(subtraction != nullptr);
    assert(subtraction->getOperator() == BinaryOperator::SUBTRACT);
}
