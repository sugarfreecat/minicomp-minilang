
#ifndef PARSER_HPP
#define PARSER_HPP

#include "../lexer/token.hpp"
#include "../ast/program_node.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class BlockNode;
class ExpressionNode;
class RelationalExpressionNode;
class StatementNode;

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    std::unique_ptr<ProgramNode> parseProgram();

private:
    // Token management
    std::vector<Token> tokens_;
    std::size_t current_ = 0;

    const Token& peek() const;
    Token advance();

    bool check(TokenType type) const;
    bool match(TokenType type);

    bool isAtEnd() const;

    Token consume(
        TokenType type,
        const std::string& message
    );

    void syntaxError(const std::string& message) const;

    // Grammar rules
    std::unique_ptr<BlockNode> parseBlock();
    void parseLines(BlockNode& block);
    void parseLinesTail(BlockNode& block);
    void parseLine(BlockNode& block);
    std::unique_ptr<StatementNode> parseCommand();

    std::unique_ptr<StatementNode> parseAssignment();
    std::unique_ptr<StatementNode> parseIO();
    std::unique_ptr<StatementNode> parseControl();
    std::unique_ptr<StatementNode> parseConditional();
    std::unique_ptr<BlockNode> parseConditionalTail();
    std::unique_ptr<StatementNode> parseLoop();

    std::unique_ptr<ExpressionNode> parseExpression();
    std::unique_ptr<ExpressionNode> parseExpressionTail(
        std::unique_ptr<ExpressionNode> left
    );
    std::unique_ptr<ExpressionNode> parseSimpleExpression();
    std::unique_ptr<ExpressionNode> parseSimpleExpressionTail(
        std::unique_ptr<ExpressionNode> left
    );
    std::unique_ptr<ExpressionNode> parseTerm();
    std::unique_ptr<ExpressionNode> parseFactor();

    std::unique_ptr<RelationalExpressionNode> parseRelational();
    TokenType parseRelop();
};

#endif