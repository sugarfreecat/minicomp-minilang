
#include "lexer.hpp"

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