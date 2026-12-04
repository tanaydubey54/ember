#pragma once
#include "parser.h"
#include <map>
#include <set>

// Checks things the parser can't: names, scopes and function calls.
// Errors are collected in a list instead of stopping at the first one.
class Analyzer {
public:
    vector<string> analyze(const Node* program);

private:
    vector<string> errors;
    map<string, int> functions;   // function name -> number of parameters
    vector<set<string>> scopes;   // innermost scope is at the back

    void error(int line, const string& message);
    void declareVariable(const string& name, int line);
    bool isDeclared(const string& name);

    void checkFunction(const Node* func);
    void checkBlock(const Node* block);
    void checkStatement(const Node* stmt);
    void checkExpression(const Node* expr);
};
