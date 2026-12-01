#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include "../ast/program_node.hpp"

#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <unordered_map>

class BlockNode;
class ExpressionNode;
class RelationalExpressionNode;
class StatementNode;

struct InterpreterOptions {
    bool trace = false;
};

class InterpreterError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Interpreter {
public:
    Interpreter(
        std::istream& input,
        std::ostream& output,
        std::ostream& traceOutput,
        InterpreterOptions options = {}
    );

    void run(const ProgramNode& program);

private:
    using Value = std::int32_t;
    using SymbolTable = std::unordered_map<std::string, Value>;

    static constexpr std::size_t MaxVariables = 26;

    std::istream& input_;
    std::ostream& output_;
    std::ostream& traceOutput_;
    InterpreterOptions options_;
    SymbolTable symbols_;

    void executeBlock(const BlockNode& block);
    void executeStatement(const StatementNode& statement);
    Value evaluateExpression(const ExpressionNode& expression);
    bool evaluateRelation(const RelationalExpressionNode& relation);

    Value& getOrCreateSymbol(const std::string& name);
    Value checkedValue(std::int64_t value) const;
    void writeTrace(const std::string& event);
};

#endif
