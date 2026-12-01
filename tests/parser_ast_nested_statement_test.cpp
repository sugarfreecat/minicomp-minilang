#include "../src/ast/assignment_node.hpp"
#include "../src/ast/block_node.hpp"
#include "../src/ast/if_node.hpp"
#include "../src/ast/while_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer(
        "program demo: begin "
        "value = 2; "
        "if value > 0 then begin "
        "while value > 0 do begin value = value - 1; end; "
        "end; "
        "end."
    );
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 2);
    assert(dynamic_cast<const AssignmentNode*>(statements[0].get()) != nullptr);

    const auto* conditional = dynamic_cast<const IfNode*>(statements[1].get());
    assert(conditional != nullptr);
    assert(conditional->getThenBlock().getStatements().size() == 1);
    const auto* loop = dynamic_cast<const WhileNode*>(
        conditional->getThenBlock().getStatements()[0].get()
    );
    assert(loop != nullptr);
    assert(loop->getBody().getStatements().size() == 1);
    assert(dynamic_cast<const AssignmentNode*>(
               loop->getBody().getStatements()[0].get()
           ) != nullptr);
}
