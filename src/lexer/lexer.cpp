#include "lexer.h"
#include <cctype> // Needed for std::isdigit, std::isalpha, std::isalnum

// Fixed: Changed lexer::lexer to Lexer::Lexer
Lexer::Lexer(const std::string& source) : source(source), start(0), current(0), line(1) {
    keywords["let"] = TokenType::LET;
    keywords["if"] = TokenType::IF;
    keywords["else"] = TokenType::ELSE;
    keywords["while"] = TokenType::WHILE;
    keywords["input"] = TokenType::INPUT;
    keywords["print"] = TokenType::PRINT;
    keywords["true"] = TokenType::BOOLEAN;
    keywords["false"] = TokenType::BOOLEAN;
}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }
    tokens.push_back({TokenType::EOF_TOKEN, "", line});
    return tokens;
}

bool Lexer::isAtEnd() { return current >= source.length(); }

char Lexer::advance() { return source[current++]; }

char Lexer::peek() { return isAtEnd() ? '\0' : source[current]; }

bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '/': 
            if (match('/')) { // Skip comments starting with //
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH);
            }
            break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '<': addToken(TokenType::LESS); break;
        case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
        case ' ': case '\r': case '\t': break; // Skip whitespace
        case '\n': line++; break;
        default:
            if (std::isdigit(c)) {
                number();
            } else if (std::isalpha(c) || c == '_') {
                identifier();
            } else {
                // Unrecognized character (could add ERROR token here)
            }
            break;
    }
}

void Lexer::number() {
    while (std::isdigit(peek())) advance();
    addToken(TokenType::NUMBER);
}

void Lexer::identifier() {
    while (std::isalnum(peek()) || peek() == '_') advance();
    std::string text = source.substr(start, current - start);
    TokenType type = keywords.count(text) ? keywords[text] : TokenType::IDENTIFIER;
    addToken(type);
}

void Lexer::addToken(TokenType type) {
    std::string text = source.substr(start, current - start);
    tokens.push_back({type, text, line});
}