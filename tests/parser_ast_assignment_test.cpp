#include "../src/ast/assignment_node.hpp"
#include "../src/ast/block_node.hpp"
#include "../src/ast/identifier_node.hpp"
#include "../src/ast/program_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>

int main() {
    Lexer lexer("program demo: begin target = source; end.");
    Parser parser(lexer.tokenize());
    auto program = parser.parseProgram();

    const auto& statements = program->getBlock().getStatements();
    assert(statements.size() == 1);

    const auto* assignment =
        dynamic_cast<const AssignmentNode*>(statements[0].get());
    assert(assignment != nullptr);
    assert(assignment->getTarget().getName() == "target");

    const auto* source =
        dynamic_cast<const IdentifierNode*>(&assignment->getValue());
    assert(source != nullptr);
    assert(source->getName() == "source");
}
