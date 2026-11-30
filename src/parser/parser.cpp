
#include "parser.hpp"

#include <utility>

#include <sstream>
#include <stdexcept>

Parser::Parser(std::vector<Token> tokens)
    : tokens_(std::move(tokens)) {

    if (tokens_.empty()) {
        throw std::invalid_argument(
            "Parser requires a non-empty token sequence"
        );
    }

    if (tokens_.back().type != TokenType::EOF_TOKEN) {
        throw std::invalid_argument(
            "Token sequence must end with EOF_TOKEN"
        );
    }
}

const Token& Parser::peek() const {
    return tokens_[current_];
}

Token Parser::advance() {
    if (!isAtEnd()) {
        return tokens_[current_++];
    }

    return peek();
}

bool Parser::check(TokenType type) const {
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (!check(type)) {
        return false;
    }

    advance();
    return true;
}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::EOF_TOKEN;
}


void Parser::syntaxError(const std::string& message) const {
    const Token& token = peek();

    std::ostringstream errorMessage;

    errorMessage
        << "Syntax error at line " << token.line
        << ", column " << token.column
        << ": " << message;

    throw std::runtime_error(errorMessage.str());
}

Token Parser::consume(
    TokenType type,
    const std::string& message
) {
    if (check(type)) {
        return advance();
    }

    const Token& token = peek();

    std::ostringstream errorMessage;

    errorMessage
        << message
        << ", found '";

    if (token.type == TokenType::EOF_TOKEN) {
        errorMessage << "EOF";
    } else {
        errorMessage << token.lexeme;
    }

    errorMessage << "'";

    syntaxError(errorMessage.str());

    return token;
}

void Parser::parseProgram() {
    consume(TokenType::PROGRAM, "Expected 'program'");
    consume(TokenType::ID, "Expected program name");
    consume(TokenType::COLON, "Expected ':' after program name");

    parseBlock();

    consume(TokenType::DOT, "Expected '.' at the end of program");
    consume(TokenType::EOF_TOKEN, "Expected end of file");
}

void Parser::parseBlock() {
    consume(TokenType::BEGIN, "Expected 'begin'");

    parseLines();

    consume(TokenType::END, "Expected 'end' to close block");
}

void Parser::parseLines() {
    parseLine();
    parseLinesTail();
}

void Parser::parseLinesTail() {
    if (
        check(TokenType::ID) ||
        check(TokenType::READ) ||
        check(TokenType::WRITE) ||
        check(TokenType::IF) ||
        check(TokenType::WHILE) ||
        check(TokenType::SEMICOLON)
    ) {
        parseLine();
        parseLinesTail();
    } else if (check(TokenType::END)) {
        // epsilon
    } else {
        syntaxError("Expected a statement or 'end'");
    }
}

void Parser::parseLine() {
    parseCommand();

    consume(
        TokenType::SEMICOLON,
        "Expected ';' after command"
    );
}

void Parser::parseCommand() {
    if (check(TokenType::ID)) {
        parseAssignment();
    } else if (
        check(TokenType::READ) ||
        check(TokenType::WRITE)
    ) {
        parseIO();
    } else if (
        check(TokenType::IF) ||
        check(TokenType::WHILE)
    ) {
        parseControl();
    } else if (check(TokenType::SEMICOLON)) {
        // epsilon: empty command
    } else {
        syntaxError("Expected a command");
    }
}

void Parser::parseAssignment() {
    consume(TokenType::ID, "Expected variable name");
    consume(TokenType::ASSIGN, "Expected '=' in assignment");

    parseExpression();
}

void Parser::parseIO() {
    if (match(TokenType::READ)) {
        consume(TokenType::LPAREN, "Expected '(' after 'read'");
        consume(TokenType::ID, "Expected variable name inside 'read'");
        consume(TokenType::RPAREN, "Expected ')' after variable name");
    } else if (match(TokenType::WRITE)) {
        consume(TokenType::LPAREN, "Expected '(' after 'write'");
        parseExpression();
        consume(TokenType::RPAREN, "Expected ')' after expression");
    } else {
        syntaxError("Expected 'read' or 'write'");
    }
}

void Parser::parseControl() {
    if (check(TokenType::IF)) {
        parseConditional();
    } else if (check(TokenType::WHILE)) {
        parseLoop();
    } else {
        syntaxError("Expected 'if' or 'while'");
    }
}

void Parser::parseConditional() {
    consume(TokenType::IF, "Expected 'if'");

    parseRelational();

    consume(TokenType::THEN, "Expected 'then' after condition");

    parseBlock();

    parseConditionalTail();
}

void Parser::parseConditionalTail() {
    if (match(TokenType::ELSE)) {
        parseBlock();
    } else {
        // epsilon
    }
}

void Parser::parseLoop() {
    consume(TokenType::WHILE, "Expected 'while'");

    parseRelational();

    consume(TokenType::DO, "Expected 'do' after condition");

    parseBlock();
}

void Parser::parseExpression() {
    parseSimpleExpression();
    parseExpressionTail();
}

void Parser::parseExpressionTail() {
    if (match(TokenType::PLUS)) {
        parseExpression();
    } else if (match(TokenType::MINUS)) {
        parseExpression();
    } else {
        // epsilon
    }
}

void Parser::parseSimpleExpression() {
    parseTerm();
    parseSimpleExpressionTail();
}

void Parser::parseSimpleExpressionTail() {
    if (match(TokenType::TIMES)) {
        parseSimpleExpression();
    } else if (match(TokenType::DIVIDE)) {
        parseSimpleExpression();
    } else {
        // epsilon
    }
}

void Parser::parseTerm() {
    if (check(TokenType::LPAREN)) {
        consume(TokenType::LPAREN, "Expected '('");

        parseExpression();

        consume(TokenType::RPAREN, "Expected ')' after expression");
    } else {
        parseFactor();
    }
}

void Parser::parseFactor() {
    if (match(TokenType::ID)) {
        // Identifier
    } else if (match(TokenType::NUMBER)) {
        // Number
    } else {
        syntaxError("Expected identifier or number");
    }
}

void Parser::parseRelational() {
    parseExpression();
    parseRelop();
    parseExpression();
}

void Parser::parseRelop() {
    if (
        match(TokenType::EQ) ||
        match(TokenType::LT) ||
        match(TokenType::GT)
    ) {
        // Relational operator recognized
    } else {
        syntaxError("Expected relational operator (==, < or >)");
    }
}