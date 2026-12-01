#include "../src/ast/assignment_node.hpp"
#include "../src/ast/block_node.hpp"
#include "../src/ast/identifier_node.hpp"
#include "../src/ast/number_node.hpp"
#include "../src/ast/program_node.hpp"
#include "../src/ast/read_node.hpp"
#include "../src/ast/write_node.hpp"
#include "../src/lexer/lexer.hpp"
#include "../src/parser/parser.hpp"

#include <cassert>
#include <memory>
#include <string>

int main() {
    Lexer lexer(
        "program demo: begin ; counter = 7; read(input); write(counter); end."
    );
    Parser parser(lexer.tokenize());

    std::unique_ptr<ProgramNode> program = parser.parseProgram();
    const auto& statements = program->getBlock().getStatements();

    assert(statements.size() == 3);

    const auto* assignment =
        dynamic_cast<const AssignmentNode*>(statements[0].get());
    assert(assignment != nullptr);
    assert(assignment->getTarget().getName() == "counter");
    const auto* assignedNumber =
        dynamic_cast<const NumberNode*>(&assignment->getValue());
    assert(assignedNumber != nullptr);
    assert(assignedNumber->getValue() == 7);

    const auto* read = dynamic_cast<const ReadNode*>(statements[1].get());
    assert(read != nullptr);
    assert(read->getIdentifier().getName() == "input");

    const auto* write = dynamic_cast<const WriteNode*>(statements[2].get());
    assert(write != nullptr);
    const auto* writtenIdentifier =
        dynamic_cast<const IdentifierNode*>(&write->getExpression());
    assert(writtenIdentifier != nullptr);
    assert(writtenIdentifier->getName() == "counter");
}
