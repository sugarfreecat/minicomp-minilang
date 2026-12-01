#include "../src/ast/block_node.hpp"
#include "../src/ast/if_node.hpp"
#include "../src/ast/number_node.hpp"
#include "../src/ast/relational_expression_node.hpp"
#include "../src/ast/write_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer(
        "program demo: begin "
        "if value < 10 then begin write(value); end "
        "else begin write(0); end; "
        "end."
    );
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 1);

    const auto* conditional =
        dynamic_cast<const IfNode*>(statements[0].get());
    assert(conditional != nullptr);
    assert(conditional->getCondition().getOperator() ==
           RelationalOperator::LESS_THAN);
    assert(conditional->getThenBlock().getStatements().size() == 1);
    const auto* thenWrite = dynamic_cast<const WriteNode*>(
        conditional->getThenBlock().getStatements()[0].get()
    );
    assert(thenWrite != nullptr);

    const BlockNode* elseBlock = conditional->getElseBlock();
    assert(elseBlock != nullptr);
    assert(elseBlock->getStatements().size() == 1);
    const auto* elseWrite =
        dynamic_cast<const WriteNode*>(elseBlock->getStatements()[0].get());
    assert(elseWrite != nullptr);
    const auto* elseValue =
        dynamic_cast<const NumberNode*>(&elseWrite->getExpression());
    assert(elseValue != nullptr);
    assert(elseValue->getValue() == 0);

    Lexer noElseLexer(
        "program demo: begin "
        "if value == 10 then begin write(value); end; "
        "end."
    );
    Parser noElseParser(noElseLexer.tokenize());
    auto noElseProgram = noElseParser.parseProgram();

    const auto& noElseStatements =
        noElseProgram->getBlock().getStatements();
    assert(noElseStatements.size() == 1);
    const auto* noElseConditional =
        dynamic_cast<const IfNode*>(noElseStatements[0].get());
    assert(noElseConditional != nullptr);
    assert(noElseConditional->getCondition().getOperator() ==
           RelationalOperator::EQUAL);
    assert(noElseConditional->getElseBlock() == nullptr);
}
