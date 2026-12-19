
#include <bits/stdc++.h>
#include "lexer.h"
using namespace std;

int main()
{
    string source = "a == 10; b != 5; c >= 20; d <= 30; true && false || true;";
    Lexer lexer(source);

    vector<Token> tokens = lexer.scanTokens();

    for (auto token : tokens)
    {
        cout << "Lexeme: " << token.lexeme
             << " | Type: " << static_cast<int>(token.type)
             << " | Line: " << token.line
             << " | Column: " << token.column << endl;
    }

    return 0;
}
