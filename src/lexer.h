
#pragma once

#include "token.h"
#include <vector>
#include <string>

class Lexer
{
private:
    string source;
    vector<Token> tokens;

    int start = 0;
    int current = 0;

    int line = 1;
    int column = 1;

    int startLine = 1;
    int startColumn = 1;

    char advance();
    void addToken(TokenType type);
    bool isAtEnd();

    void scanToken();
    void scanNumber();
    bool isDigit(char ch);
    bool match(char expected);
    void scanIdentifier();
    bool isAlpha(char ch);
    bool isAlphaNumeric(char ch);
    void scanString();

public:
    Lexer(string source_);

    vector<Token> scanTokens();
};
