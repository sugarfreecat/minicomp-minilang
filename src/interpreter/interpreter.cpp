#include "interpreter.hpp"

#include "../ast/assignment_node.hpp"
#include "../ast/binary_expression_node.hpp"
#include "../ast/block_node.hpp"
#include "../ast/expression_node.hpp"
#include "../ast/identifier_node.hpp"
#include "../ast/if_node.hpp"
#include "../ast/number_node.hpp"
#include "../ast/read_node.hpp"
#include "../ast/relational_expression_node.hpp"
#include "../ast/statement_node.hpp"
#include "../ast/while_node.hpp"
#include "../ast/write_node.hpp"

#include <limits>
#include <string>

Interpreter::Interpreter(
    std::istream& input,
    std::ostream& output,
    std::ostream& traceOutput,
    InterpreterOptions options
)
    : input_(input),
      output_(output),
      traceOutput_(traceOutput),
      options_(options) {
}

void Interpreter::run(const ProgramNode& program) {
    symbols_.clear();
    executeBlock(program.getBlock());
}

void Interpreter::executeBlock(const BlockNode& block) {
    for (const auto& statement : block.getStatements()) {
        executeStatement(*statement);
    }
}

void Interpreter::executeStatement(const StatementNode& statement) {
    if (const auto* assignment = dynamic_cast<const AssignmentNode*>(&statement)) {
        const Value value = evaluateExpression(assignment->getValue());
        const std::string& name = assignment->getTarget().getName();
        getOrCreateSymbol(name) = value;
        writeTrace("assign " + name + " = " + std::to_string(value));
        return;
    }

    if (const auto* write = dynamic_cast<const WriteNode*>(&statement)) {
        const Value value = evaluateExpression(write->getExpression());
        output_ << value << '\n';
        if (!output_) {
            throw InterpreterError("Failed to write program output");
        }
        writeTrace("write " + std::to_string(value));
        return;
    }

    if (const auto* read = dynamic_cast<const ReadNode*>(&statement)) {
        std::int64_t inputValue = 0;
        if (!(input_ >> inputValue)) {
            throw InterpreterError("Invalid or exhausted input");
        }

        const Value value = checkedValue(inputValue);
        const std::string& name = read->getIdentifier().getName();
        getOrCreateSymbol(name) = value;
        writeTrace("read " + name + " = " + std::to_string(value));
        return;
    }

    if (const auto* conditional = dynamic_cast<const IfNode*>(&statement)) {
        const bool condition = evaluateRelation(conditional->getCondition());
        writeTrace(std::string("if condition = ") + (condition ? "true" : "false"));

        if (condition) {
            executeBlock(conditional->getThenBlock());
        } else if (const BlockNode* elseBlock = conditional->getElseBlock()) {
            executeBlock(*elseBlock);
        }
        return;
    }

    if (const auto* loop = dynamic_cast<const WhileNode*>(&statement)) {
        std::size_t iteration = 0;
        while (evaluateRelation(loop->getCondition())) {
            ++iteration;
            writeTrace(
                "while iteration " + std::to_string(iteration) +
                " condition = true"
            );
            executeBlock(loop->getBody());
        }
        writeTrace("while condition = false");
        return;
    }

    throw InterpreterError("Unsupported statement type");
}

Interpreter::Value Interpreter::evaluateExpression(
    const ExpressionNode& expression
) {
    if (const auto* number = dynamic_cast<const NumberNode*>(&expression)) {
        return checkedValue(number->getValue());
    }

    if (const auto* identifier = dynamic_cast<const IdentifierNode*>(&expression)) {
        return getOrCreateSymbol(identifier->getName());
    }

    if (const auto* binary =
            dynamic_cast<const BinaryExpressionNode*>(&expression)) {
        const Value left = evaluateExpression(binary->getLeft());
        const Value right = evaluateExpression(binary->getRight());
        std::int64_t result = 0;

        switch (binary->getOperator()) {
            case BinaryOperator::ADD:
                result = static_cast<std::int64_t>(left) + right;
                break;
            case BinaryOperator::SUBTRACT:
                result = static_cast<std::int64_t>(left) - right;
                break;
            case BinaryOperator::MULTIPLY:
                result = static_cast<std::int64_t>(left) * right;
                break;
            case BinaryOperator::DIVIDE:
                if (right == 0) {
                    throw InterpreterError("Division by zero");
                }
                result = left / right;
                break;
            default:
                throw InterpreterError("Unsupported binary operator");
        }

        return checkedValue(result);
    }

    throw InterpreterError("Unsupported expression type");
}

bool Interpreter::evaluateRelation(
    const RelationalExpressionNode& relation
) {
    const Value left = evaluateExpression(relation.getLeft());
    const Value right = evaluateExpression(relation.getRight());

    switch (relation.getOperator()) {
        case RelationalOperator::EQUAL:
            return left == right;
        case RelationalOperator::LESS_THAN:
            return left < right;
        case RelationalOperator::GREATER_THAN:
            return left > right;
        default:
            throw InterpreterError("Unsupported relational operator");
    }
}

Interpreter::Value& Interpreter::getOrCreateSymbol(const std::string& name) {
    const auto existing = symbols_.find(name);
    if (existing != symbols_.end()) {
        return existing->second;
    }

    if (symbols_.size() >= MaxVariables) {
        throw InterpreterError("Maximum number of variables (26) exceeded");
    }

    return symbols_.emplace(name, 0).first->second;
}

Interpreter::Value Interpreter::checkedValue(std::int64_t value) const {
    if (value < 0 ||
        value > std::numeric_limits<Value>::max()) {
        throw InterpreterError("Value is outside the supported range");
    }

    return static_cast<Value>(value);
}

void Interpreter::writeTrace(const std::string& event) {
    if (!options_.trace) {
        return;
    }

    traceOutput_ << "[trace] " << event << '\n';
    if (!traceOutput_) {
        throw InterpreterError("Failed to write trace output");
    }
}
