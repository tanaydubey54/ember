#pragma once
#include "lexer.h"
#include <memory>

// One node type for the whole tree. What the children mean depends on the type:
enum NodeType {
    PROGRAM, FUNCTION, PARAM, BLOCK, VAR_DECL, ASSIGN_STMT, IF_STMT, WHILE_STMT,
    RETURN_STMT, EXPR_STMT, BINARY, NUMBER_LIT, VARIABLE, CALL
};

struct Node {
    NodeType type;
    string value;
    int line;
    vector<unique_ptr<Node>> children;
};

class Parser {
public:
    Parser(vector<Token> tokens);
    unique_ptr<Node> parseProgram();

private:
    vector<Token> tokens;
    size_t pos = 0;

    Token& current();
    bool check(TokenType type);
    Token expect(TokenType type, const string& message);
    unique_ptr<Node> makeNode(NodeType type, const string& value, int line);

    unique_ptr<Node> parseFunction();
    unique_ptr<Node> parseBlock();
    unique_ptr<Node> parseStatement();

    // one function per precedence level, lowest to highest
    unique_ptr<Node> parseExpression();  // == != < > <= >=
    unique_ptr<Node> parseAdditive();    // + -
    unique_ptr<Node> parseTerm();        // * /
    unique_ptr<Node> parsePrimary();     // numbers, variables, calls
};

string nodeName(NodeType type);
void printTree(const Node* node, int depth = 0);
