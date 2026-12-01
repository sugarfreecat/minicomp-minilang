
#include "parser.hpp"

#include "../ast/assignment_node.hpp"
#include "../ast/binary_expression_node.hpp"
#include "../ast/block_node.hpp"
#include "../ast/identifier_node.hpp"
#include "../ast/if_node.hpp"
#include "../ast/number_node.hpp"
#include "../ast/read_node.hpp"
#include "../ast/relational_expression_node.hpp"
#include "../ast/statement_node.hpp"
#include "../ast/while_node.hpp"
#include "../ast/write_node.hpp"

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

std::unique_ptr<ProgramNode> Parser::parseProgram() {
    consume(TokenType::PROGRAM, "Expected 'program'");
    consume(TokenType::ID, "Expected program name");
    consume(TokenType::COLON, "Expected ':' after program name");

    auto block = parseBlock();

    consume(TokenType::DOT, "Expected '.' at the end of program");
    consume(TokenType::EOF_TOKEN, "Expected end of file");

    return std::make_unique<ProgramNode>(std::move(block));
}

std::unique_ptr<BlockNode> Parser::parseBlock() {
    consume(TokenType::BEGIN, "Expected 'begin'");

    auto block = std::make_unique<BlockNode>();
    parseLines(*block);

    consume(TokenType::END, "Expected 'end' to close block");

    return block;
}

void Parser::parseLines(BlockNode& block) {
    parseLine(block);
    parseLinesTail(block);
}

void Parser::parseLinesTail(BlockNode& block) {
    if (
        check(TokenType::ID) ||
        check(TokenType::READ) ||
        check(TokenType::WRITE) ||
        check(TokenType::IF) ||
        check(TokenType::WHILE) ||
        check(TokenType::SEMICOLON)
    ) {
        parseLine(block);
        parseLinesTail(block);
    } else if (check(TokenType::END)) {
        // epsilon
    } else {
        syntaxError("Expected a statement or 'end'");
    }
}

void Parser::parseLine(BlockNode& block) {
    std::unique_ptr<StatementNode> statement = parseCommand();

    if (!match(TokenType::SEMICOLON) && !check(TokenType::END)) {
        consume(TokenType::SEMICOLON, "Expected ';' after command");
    }

    if (statement) {
        block.addStatement(std::move(statement));
    }
}

std::unique_ptr<StatementNode> Parser::parseCommand() {
    if (check(TokenType::ID)) {
        return parseAssignment();
    } else if (
        check(TokenType::READ) ||
        check(TokenType::WRITE)
    ) {
        return parseIO();
    } else if (
        check(TokenType::IF) ||
        check(TokenType::WHILE)
    ) {
        return parseControl();
    } else if (check(TokenType::SEMICOLON)) {
        return nullptr;
    } else {
        syntaxError("Expected a command");
    }

    return nullptr;
}

std::unique_ptr<StatementNode> Parser::parseAssignment() {
    Token target = consume(TokenType::ID, "Expected variable name");
    consume(TokenType::ASSIGN, "Expected '=' in assignment");

    auto value = parseExpression();

    return std::make_unique<AssignmentNode>(
        std::make_unique<IdentifierNode>(std::move(target.lexeme)),
        std::move(value)
    );
}

std::unique_ptr<StatementNode> Parser::parseIO() {
    if (match(TokenType::READ)) {
        consume(TokenType::LPAREN, "Expected '(' after 'read'");
        Token identifier =
            consume(TokenType::ID, "Expected variable name inside 'read'");
        consume(TokenType::RPAREN, "Expected ')' after variable name");

        return std::make_unique<ReadNode>(
            std::make_unique<IdentifierNode>(std::move(identifier.lexeme))
        );
    } else if (match(TokenType::WRITE)) {
        consume(TokenType::LPAREN, "Expected '(' after 'write'");
        auto expression = parseExpression();
        consume(TokenType::RPAREN, "Expected ')' after expression");

        return std::make_unique<WriteNode>(std::move(expression));
    } else {
        syntaxError("Expected 'read' or 'write'");
    }

    return nullptr;
}

std::unique_ptr<StatementNode> Parser::parseControl() {
    if (check(TokenType::IF)) {
        return parseConditional();
    } else if (check(TokenType::WHILE)) {
        return parseLoop();
    } else {
        syntaxError("Expected 'if' or 'while'");
    }

    return nullptr;
}

std::unique_ptr<StatementNode> Parser::parseConditional() {
    consume(TokenType::IF, "Expected 'if'");

    auto condition = parseRelational();

    consume(TokenType::THEN, "Expected 'then' after condition");

    auto thenBlock = parseBlock();
    auto elseBlock = parseConditionalTail();

    return std::make_unique<IfNode>(
        std::move(condition),
        std::move(thenBlock),
        std::move(elseBlock)
    );
}

std::unique_ptr<BlockNode> Parser::parseConditionalTail() {
    if (match(TokenType::ELSE)) {
        return parseBlock();
    } else {
        // epsilon
        return nullptr;
    }
}

std::unique_ptr<StatementNode> Parser::parseLoop() {
    consume(TokenType::WHILE, "Expected 'while'");

    auto condition = parseRelational();

    consume(TokenType::DO, "Expected 'do' after condition");

    auto body = parseBlock();

    return std::make_unique<WhileNode>(
        std::move(condition),
        std::move(body)
    );
}

std::unique_ptr<ExpressionNode> Parser::parseExpression() {
    auto expression = parseSimpleExpression();
    return parseExpressionTail(std::move(expression));
}

std::unique_ptr<ExpressionNode> Parser::parseExpressionTail(
    std::unique_ptr<ExpressionNode> left
) {
    if (match(TokenType::PLUS)) {
        return std::make_unique<BinaryExpressionNode>(
            BinaryOperator::ADD,
            std::move(left),
            parseExpression()
        );
    } else if (match(TokenType::MINUS)) {
        return std::make_unique<BinaryExpressionNode>(
            BinaryOperator::SUBTRACT,
            std::move(left),
            parseExpression()
        );
    } else {
        // epsilon
        return left;
    }
}

std::unique_ptr<ExpressionNode> Parser::parseSimpleExpression() {
    auto expression = parseTerm();
    return parseSimpleExpressionTail(std::move(expression));
}

std::unique_ptr<ExpressionNode> Parser::parseSimpleExpressionTail(
    std::unique_ptr<ExpressionNode> left
) {
    if (match(TokenType::TIMES)) {
        return std::make_unique<BinaryExpressionNode>(
            BinaryOperator::MULTIPLY,
            std::move(left),
            parseSimpleExpression()
        );
    } else if (match(TokenType::DIVIDE)) {
        return std::make_unique<BinaryExpressionNode>(
            BinaryOperator::DIVIDE,
            std::move(left),
            parseSimpleExpression()
        );
    } else {
        // epsilon
        return left;
    }
}

std::unique_ptr<ExpressionNode> Parser::parseTerm() {
    if (check(TokenType::LPAREN)) {
        consume(TokenType::LPAREN, "Expected '('");

        auto expression = parseExpression();

        consume(TokenType::RPAREN, "Expected ')' after expression");

        return expression;
    } else {
        return parseFactor();
    }
}

std::unique_ptr<ExpressionNode> Parser::parseFactor() {
    if (check(TokenType::ID)) {
        Token identifier = advance();
        return std::make_unique<IdentifierNode>(std::move(identifier.lexeme));
    } else if (check(TokenType::NUMBER)) {
        Token number = advance();
        return std::make_unique<NumberNode>(std::stoi(number.lexeme));
    } else {
        syntaxError("Expected identifier or number");
    }

    return nullptr;
}

std::unique_ptr<RelationalExpressionNode> Parser::parseRelational() {
    auto left = parseExpression();
    const TokenType op = parseRelop();
    auto right = parseExpression();

    RelationalOperator relationalOperator;
    switch (op) {
        case TokenType::EQ:
            relationalOperator = RelationalOperator::EQUAL;
            break;
        case TokenType::LT:
            relationalOperator = RelationalOperator::LESS_THAN;
            break;
        case TokenType::GT:
            relationalOperator = RelationalOperator::GREATER_THAN;
            break;
        default:
            syntaxError("Expected relational operator (==, < or >)");
            return nullptr;
    }

    return std::make_unique<RelationalExpressionNode>(
        relationalOperator,
        std::move(left),
        std::move(right)
    );
}

TokenType Parser::parseRelop() {
    if (match(TokenType::EQ)) {
        return TokenType::EQ;
    }
    if (match(TokenType::LT)) {
        return TokenType::LT;
    }
    if (match(TokenType::GT)) {
        return TokenType::GT;
    }

    syntaxError("Expected relational operator (==, < or >)");
    return TokenType::EOF_TOKEN;
}