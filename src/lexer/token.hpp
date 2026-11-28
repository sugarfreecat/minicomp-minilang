#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>

enum class TokenType {
    // Reserved words
    PROGRAM,
    BEGIN,
    END,
    READ,
    WRITE,
    IF,
    THEN,
    ELSE,
    WHILE,
    DO,
    INT,

    // Identifiers and numbers
    ID,
    NUMBER,

    // Operators
    ASSIGN,
    PLUS,
    MINUS,
    TIMES,
    DIVIDE,
    EQ,
    LT,
    GT,

    // Delimiters
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,
    COLON,
    COMMA,
    DOT,

    // Special
    EOF_TOKEN // end of file token
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

#endif