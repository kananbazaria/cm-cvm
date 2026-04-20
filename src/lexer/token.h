#pragma once
#include <string>

enum class TokenType {
    // Single-character tokens
    LEFT_PAREN, RIGHT_PAREN, PLUS, MINUS, STAR, SLASH, SEMICOLON, EQUAL, LESS,
    // Two-character tokens
    EQUAL_EQUAL,
    // Literals
    IDENTIFIER, NUMBER, BOOLEAN,
    // Keywords
    LET, IF, ELSE, WHILE, INPUT, PRINT,
    // Special
    EOF_TOKEN, ERROR
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
};