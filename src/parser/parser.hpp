
#ifndef PARSER_HPP
#define PARSER_HPP

#include "../lexer/token.hpp"

#include <cstddef>
#include <string>
#include <vector>

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    void parseProgram();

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
    void parseBlock();
    void parseLines();
    void parseLinesTail();
    void parseLine();
    void parseCommand();

    void parseAssignment();
    void parseIO();
    void parseControl();
    void parseConditional();
    void parseConditionalTail();
    void parseLoop();

    void parseExpression();
    void parseExpressionTail();
    void parseSimpleExpression();
    void parseSimpleExpressionTail();
    void parseTerm();
    void parseFactor();

    void parseRelational();
    void parseRelop();
};

#endif