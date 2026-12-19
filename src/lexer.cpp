
#include "lexer.h"
#include <stdexcept>

Lexer::Lexer(string source_)
{
    source = source_;
}

bool Lexer::isAtEnd()
{
    return current >= (int)source.size();
}

char Lexer::advance()
{
    char ch = source[current++];

    if (ch == '\n')
    {
        line++;
        column = 1;
    }
    else
    {
        column++;
    }

    return ch;
}

void Lexer::addToken(TokenType type)
{
    string text = source.substr(start, current - start);
    tokens.push_back({type, text, startLine, startColumn});
}

void Lexer::scanToken()
{
    char ch = advance();

    switch (ch)
    {
    case '+':
        addToken(TokenType::PLUS);
        break;

    case '-':
        addToken(TokenType::MINUS);
        break;

    case '*':
        addToken(TokenType::MULTIPLY);
        break;

    case '/':
        if (match('/'))
        {
            while (!isAtEnd() && source[current] != '\n')
            {
                advance();
            }
        }
        else
        {
            addToken(TokenType::DIVIDE);
        }
        break;

    case '(':
        addToken(TokenType::LEFT_PAREN);
        break;

    case ')':
        addToken(TokenType::RIGHT_PAREN);
        break;

    case '{':
        addToken(TokenType::LEFT_BRACE);
        break;

    case '}':
        addToken(TokenType::RIGHT_BRACE);
        break;

    case ';':
        addToken(TokenType::SEMICOLON);
        break;

    case ',':
        addToken(TokenType::COMMA);
        break;

    case '=':
        addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
        break;

    case '!':
        addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
        break;

    case '>':
        addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
        break;

    case '<':
        addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
        break;
    case '&':
        if (match('&'))
            addToken(TokenType::AND);
        else
            throw runtime_error("Expected '&' after '&'");
        break;

    case '|':
        if (match('|'))
            addToken(TokenType::OR);
        else
            throw runtime_error("Expected '|' after '|'");
        break;
    case '"':
        scanString();
        break;
    case ' ':
    case '\r':
    case '\t':
    case '\n':
        break;

    default:
        if (isDigit(ch))
        {
            scanNumber();
        }
        else if (isAlpha(ch))
        {
            scanIdentifier();
        }
        else
        {
            throw runtime_error(
                "Unexpected character: " + string(1, ch));
        }
    }
}

vector<Token> Lexer::scanTokens()
{
    while (!isAtEnd())
    {
        start = current;
        startLine = line;
        startColumn = column;

        scanToken();
    }

    tokens.push_back({TokenType::END_OF_FILE,
                      "",
                      line,
                      column});

    return tokens;
}
bool Lexer::isDigit(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool Lexer::match(char expected)
{
    if (isAtEnd() || source[current] != expected)
        return false;

    advance();
    return true;
}

void Lexer::scanNumber()
{
    while (!isAtEnd() && isDigit(source[current]))
    {
        advance();
    }

    if (!isAtEnd() && source[current] == '.' &&
        current + 1 < (int)source.size() &&
        isDigit(source[current + 1]))
    {
        advance();

        while (!isAtEnd() && isDigit(source[current]))
        {
            advance();
        }
    }

    addToken(TokenType::NUMBER);
}
bool Lexer::isAlpha(char ch)
{
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z') ||
           ch == '_';
}

bool Lexer::isAlphaNumeric(char ch)
{
    return isAlpha(ch) || isDigit(ch);
}
void Lexer::scanIdentifier()
{
    while (!isAtEnd() && isAlphaNumeric(source[current]))
    {
        advance();
    }

    string text = source.substr(start, current - start);

    if (text == "let")
        addToken(TokenType::LET);
    else if (text == "if")
        addToken(TokenType::IF);
    else if (text == "else")
        addToken(TokenType::ELSE);
    else if (text == "while")
        addToken(TokenType::WHILE);
    else if (text == "print")
        addToken(TokenType::PRINT);
    else if (text == "true")
        addToken(TokenType::TRUE);
    else if (text == "false")
        addToken(TokenType::FALSE);
    else if (text == "null")
        addToken(TokenType::NULL_VALUE);
    else
        addToken(TokenType::IDENTIFIER);
}

void Lexer::scanString()
{
    while (!isAtEnd() && source[current] != '"')
    {
        if (source[current] == '\\')
        {
            advance();

            if (isAtEnd())
                throw runtime_error("Unterminated string");

            char escaped = advance();

            if (escaped != 'n' && escaped != 't' &&
                escaped != '"' && escaped != '\\')
            {
                throw runtime_error("Invalid escape sequence");
            }
        }
        else
        {
            advance();
        }
    }

    if (isAtEnd())
        throw runtime_error("Unterminated string");

    // Consume the closing quotation mark.
    advance();

    addToken(TokenType::STRING);
}
