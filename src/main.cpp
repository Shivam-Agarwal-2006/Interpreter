
#include <bits/stdc++.h>
#include "lexer.h"
using namespace std;

int main()
{

    string source = R"(
    // Variable declarations
    let age = 20;
    let name = "Shivam\nAgarwal";
    let isStudent = true;
    let result = age >= 18 && isStudent;

    if (result == true) {
        print("Eligible");
    } else {
        print("Not eligible");
    }
)";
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
