
#pragma once

enum class TokenType
{
    // Single-character operators
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,

    // Comparison and assignment operators
    EQUAL,
    EQUAL_EQUAL,
    BANG,
    BANG_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    // Logical operators
    AND,
    OR,

    // Punctuation
    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    SEMICOLON,
    COMMA,

    // Literals
    IDENTIFIER,
    NUMBER,
    STRING,

    // Keywords
    LET,
    IF,
    ELSE,
    WHILE,
    PRINT,
    TRUE,
    FALSE,
    NULL_VALUE,

    // Special
    END_OF_FILE
};

#include <string>
using namespace std;

struct Token
{
    TokenType type;
    string lexeme;

    int line;
    int column;
};
