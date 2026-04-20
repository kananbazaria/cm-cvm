#pragma once
#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> scanTokens();

private:
    std::string source;
    std::vector<Token> tokens;
    int start;
    int current;
    int line;
    std::unordered_map<std::string, TokenType> keywords;

    bool isAtEnd();
    char advance();
    char peek();
    bool match(char expected);
    void scanToken();
    void number();
    void identifier();
    void addToken(TokenType type);
};