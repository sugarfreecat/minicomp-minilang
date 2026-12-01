#include "ast_printer.hpp"

#include "assignment_node.hpp"
#include "binary_expression_node.hpp"
#include "block_node.hpp"
#include "identifier_node.hpp"
#include "if_node.hpp"
#include "number_node.hpp"
#include "program_node.hpp"
#include "read_node.hpp"
#include "relational_expression_node.hpp"
#include "while_node.hpp"
#include "write_node.hpp"

#include <stdexcept>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

namespace {

struct ChildNode {
    std::string label;
    const ASTNode* node;
};

std::string binaryOperatorName(BinaryOperator op) {
    switch (op) {
        case BinaryOperator::ADD:
            return "Add";
        case BinaryOperator::SUBTRACT:
            return "Subtract";
        case BinaryOperator::MULTIPLY:
            return "Multiply";
        case BinaryOperator::DIVIDE:
            return "Divide";
    }

    throw std::invalid_argument("Unsupported binary operator");
}

std::string relationalOperatorName(RelationalOperator op) {
    switch (op) {
        case RelationalOperator::EQUAL:
            return "Equal";
        case RelationalOperator::LESS_THAN:
            return "LessThan";
        case RelationalOperator::GREATER_THAN:
            return "GreaterThan";
    }

    throw std::invalid_argument("Unsupported relational operator");
}

void describeNode(
    const ASTNode& node,
    std::string& description,
    std::vector<ChildNode>& children
) {
    if (const auto* program = dynamic_cast<const ProgramNode*>(&node)) {
        description = "Program";
        children.push_back({"", &program->getBlock()});
    } else if (const auto* block = dynamic_cast<const BlockNode*>(&node)) {
        description = "Block";
        for (const auto& statement : block->getStatements()) {
            children.push_back({"", statement.get()});
        }
    } else if (const auto* assignment = dynamic_cast<const AssignmentNode*>(&node)) {
        description = "Assignment";
        children.push_back({"Target", &assignment->getTarget()});
        children.push_back({"Value", &assignment->getValue()});
    } else if (const auto* identifier = dynamic_cast<const IdentifierNode*>(&node)) {
        description = "Identifier: " + identifier->getName();
    } else if (const auto* number = dynamic_cast<const NumberNode*>(&node)) {
        description = "Number: " + std::to_string(number->getValue());
    } else if (const auto* binary = dynamic_cast<const BinaryExpressionNode*>(&node)) {
        description = "BinaryExpression: " + binaryOperatorName(binary->getOperator());
        children.push_back({"Left", &binary->getLeft()});
        children.push_back({"Right", &binary->getRight()});
    } else if (
        const auto* relational =
            dynamic_cast<const RelationalExpressionNode*>(&node)
    ) {
        description =
            "RelationalExpression: " +
            relationalOperatorName(relational->getOperator());
        children.push_back({"Left", &relational->getLeft()});
        children.push_back({"Right", &relational->getRight()});
    } else if (const auto* conditional = dynamic_cast<const IfNode*>(&node)) {
        description = "If";
        children.push_back({"Condition", &conditional->getCondition()});
        children.push_back({"Then", &conditional->getThenBlock()});
        if (const BlockNode* elseBlock = conditional->getElseBlock()) {
            children.push_back({"Else", elseBlock});
        }
    } else if (const auto* loop = dynamic_cast<const WhileNode*>(&node)) {
        description = "While";
        children.push_back({"Condition", &loop->getCondition()});
        children.push_back({"Body", &loop->getBody()});
    } else if (const auto* read = dynamic_cast<const ReadNode*>(&node)) {
        description = "Read";
        children.push_back({"", &read->getIdentifier()});
    } else if (const auto* write = dynamic_cast<const WriteNode*>(&node)) {
        description = "Write";
        children.push_back({"Expression", &write->getExpression()});
    } else {
        throw std::invalid_argument("Unsupported AST node type");
    }
}

void printNode(
    const ASTNode& node,
    std::ostream& output,
    const std::string& prefix,
    bool isLast,
    const std::string& edgeLabel,
    bool isRoot
) {
    std::string description;
    std::vector<ChildNode> children;
    describeNode(node, description, children);

    output << prefix;
    if (!isRoot) {
        output << (isLast ? "`-- " : "|-- ");
        if (!edgeLabel.empty()) {
            output << edgeLabel << ": ";
        }
    }
    output << description << '\n';

    const std::string childPrefix =
        prefix + (isRoot ? "" : isLast ? "    " : "|   ");
    for (std::size_t index = 0; index < children.size(); ++index) {
        if (children[index].node == nullptr) {
            continue;
        }
        printNode(
            *children[index].node,
            output,
            childPrefix,
            index + 1 == children.size(),
            children[index].label,
            false
        );
    }
}

}

void ASTPrinter::print(const ASTNode& root, std::ostream& output) {
    printNode(root, output, "", true, "", true);
}
