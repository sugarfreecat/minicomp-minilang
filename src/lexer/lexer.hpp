#ifndef LEXER_HPP
#define LEXER_HPP

#include "token.hpp"

#include <string>
#include <vector>

class Lexer {
public:
    explicit Lexer(const std::string& source);

    std::vector<Token> tokenize();

private:
    const std::string source_;

    std::size_t current_ = 0;

    int line_ = 1;
    int column_ = 1;

    char advance();
    char peek() const;
    bool isAtEnd() const;

    void skipIgnored();

    Token scanToken();

    Token makeToken(
        TokenType type,
        const std::string& lexeme,
        int line,
        int column
    ) const;
};

#endif