#pragma once
#include <string>
#include <vector>
using namespace std;

enum TokenType {
    // keywords
    INT_KW, IF, ELSE, WHILE, RETURN,
    // values
    IDENT, NUMBER,
    // operators
    PLUS, MINUS, STAR, SLASH, ASSIGN,
    EQ, NEQ, LT, GT, LE, GE,
    // punctuation
    LPAREN, RPAREN, LBRACE, RBRACE, COMMA, SEMI,
    END_OF_FILE
};

struct Token {
    TokenType type;
    string text;
    int line;
};

vector<Token> tokenize(const string& src);
string tokenName(TokenType type);
