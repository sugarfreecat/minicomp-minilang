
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