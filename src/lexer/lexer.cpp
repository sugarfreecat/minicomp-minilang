
#include "lexer.hpp"
#include <cctype>
#include <unordered_map>
#include <stdexcept>

Lexer::Lexer(const std::string& source)
    : source_(source) {}

char Lexer::advance() {
    char c = source_[current_++];

    if (c == '\n') {
        line_++;
        column_ = 1;
    } else {
        column_++;
    }

    return c;
}

char Lexer::peek() const {
    if (isAtEnd()) {
        return '\0';
    }

    return source_[current_];
}

bool Lexer::isAtEnd() const {
    return current_ >= source_.size();
}

Token Lexer::makeToken(
    TokenType type,
    const std::string& lexeme,
    int line,
    int column
) const {
    return Token{type, lexeme, line, column};
}

void Lexer::skipIgnored() {
    while (!isAtEnd()) {
        char c = peek();

        // ignora espaços em branco, tabulações e quebras de linha
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            advance();
            continue;
        }

        // ignora comentários de linha única (//) usando lookahead
        if (c == '/' && current_ + 1 < source_.size() && source_[current_ + 1] == '/') {

            advance(); // First slash
            advance(); // Second slash

            while (!isAtEnd() && peek() != '\n') {
                advance();
            }

            continue;
        }

        // não é um caractere ignorado, então saia do loop
        break;
    }
}

Token Lexer::scanToken() {
    skipIgnored();

    if (isAtEnd()) {
        return makeToken(TokenType::EOF_TOKEN, "", line_, column_);
    }

    int startLine = line_;
    int startColumn = column_;
    char c = peek();

    // Identifiers and reserved words
    if (c >= 'a' && c <= 'z') {
        std::string lexeme;

        while (!isAtEnd()) {
            char current = peek();

            if ((current >= 'a' && current <= 'z') ||
                (current >= '0' && current <= '9')) {
                lexeme += advance();
            } else {
                break;
            }
        }

        static const std::unordered_map<std::string, TokenType> keywords = {
            {"program", TokenType::PROGRAM},
            {"begin", TokenType::BEGIN},
            {"end", TokenType::END},
            {"read", TokenType::READ},
            {"write", TokenType::WRITE},
            {"if", TokenType::IF},
            {"then", TokenType::THEN},
            {"else", TokenType::ELSE},
            {"while", TokenType::WHILE},
            {"do", TokenType::DO},
            {"int", TokenType::INT}
        };

        auto it = keywords.find(lexeme);

        if (it != keywords.end()) {
            return makeToken(it->second, lexeme, startLine, startColumn);
        }

        return makeToken(TokenType::ID, lexeme, startLine, startColumn);
    }

    // Numbers
    if (c >= '0' && c <= '9') {
        std::string lexeme;

        while (!isAtEnd() && peek() >= '0' && peek() <= '9') {
            lexeme += advance();
        }

        return makeToken(TokenType::NUMBER, lexeme, startLine, startColumn);
    }

        // Operators and delimiters
    switch (c) {
        case '=':
            advance();

            if (!isAtEnd() && peek() == '=') {
                advance();
                return makeToken(TokenType::EQ, "==", startLine, startColumn);
            }

            return makeToken(TokenType::ASSIGN, "=", startLine, startColumn);

        case '+':
            advance();
            return makeToken(TokenType::PLUS, "+", startLine, startColumn);

        case '-':
            advance();
            return makeToken(TokenType::MINUS, "-", startLine, startColumn);

        case '*':
            advance();
            return makeToken(TokenType::TIMES, "*", startLine, startColumn);

        case '/':
            advance();
            return makeToken(TokenType::DIVIDE, "/", startLine, startColumn);

        case '<':
            advance();
            return makeToken(TokenType::LT, "<", startLine, startColumn);

        case '>':
            advance();
            return makeToken(TokenType::GT, ">", startLine, startColumn);

        case '(':
            advance();
            return makeToken(TokenType::LPAREN, "(", startLine, startColumn);

        case ')':
            advance();
            return makeToken(TokenType::RPAREN, ")", startLine, startColumn);

        case '{':
            advance();
            return makeToken(TokenType::LBRACE, "{", startLine, startColumn);

        case '}':
            advance();
            return makeToken(TokenType::RBRACE, "}", startLine, startColumn);

        case ';':
            advance();
            return makeToken(TokenType::SEMICOLON, ";", startLine, startColumn);

        case ':':
            advance();
            return makeToken(TokenType::COLON, ":", startLine, startColumn);

        case ',':
            advance();
            return makeToken(TokenType::COMMA, ",", startLine, startColumn);

        case '.':
            advance();
            return makeToken(TokenType::DOT, ".", startLine, startColumn);
    }

    throw std::runtime_error(
        "Unexpected character '" +
        std::string(1, c) +
        "' at line " +
        std::to_string(startLine) +
        ", column " +
        std::to_string(startColumn)
    );
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (true) {
        Token token = scanToken();
        tokens.push_back(token);

        if (token.type == TokenType::EOF_TOKEN) {
            break;
        }
    }

    return tokens;
}