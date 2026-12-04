#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include <fstream>
#include <iostream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "usage: ember <file> [--tokens] [--ast]\n";
        return 1;
    }

    string filename = argv[1];
    bool showTokens = false, showAst = false;
    for (int i = 2; i < argc; i++) {
        string flag = argv[i];
        if (flag == "--tokens") showTokens = true;
        if (flag == "--ast") showAst = true;
    }

    // read the whole file into a string
    ifstream file(filename);
    if (!file) {
        cout << "error: could not open " << filename << "\n";
        return 1;
    }
    stringstream buffer;
    buffer << file.rdbuf();
    string source = buffer.str();

    try {
        // 1. lexing
        vector<Token> tokens = tokenize(source);
        if (showTokens) {
            for (const Token& t : tokens) {
                cout << "line " << t.line << "\t" << tokenName(t.type) << "\t" << t.text << "\n";
            }
        }

        // 2. parsing
        Parser parser(tokens);
        unique_ptr<Node> program = parser.parseProgram();
        if (showAst) printTree(program.get());

        // 3. semantic analysis
        Analyzer analyzer;
        vector<string> errors = analyzer.analyze(program.get());
        for (const string& e : errors) cout << "error: " << e << "\n";
        if (!errors.empty()) return 1;

        // 4. code generation would go here, walking the same tree

        cout << filename << ": no errors\n";
    } catch (const exception& e) {
        // lexer and parser errors stop immediately
        cout << "error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
