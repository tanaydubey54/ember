#include "parser.h"
#include <iostream>
#include <stdexcept>

Parser::Parser(vector<Token> tokens) : tokens(tokens) {}

Token& Parser::current() { return tokens[pos]; }

bool Parser::check(TokenType type) { return current().type == type; }

// Consume a token of the given type, or stop with an error.
Token Parser::expect(TokenType type, const string& message) {
    if (!check(type)) {
        string found = check(END_OF_FILE) ? "end of file" : "'" + current().text + "'";
        throw runtime_error("line " + to_string(current().line) + ": " + message + ", found " + found);
    }
    return tokens[pos++];
}

unique_ptr<Node> Parser::makeNode(NodeType type, const string& value, int line) {
    auto node = make_unique<Node>();
    node->type = type;
    node->value = value;
    node->line = line;
    return node;
}

// program := function*
unique_ptr<Node> Parser::parseProgram() {
    auto program = makeNode(PROGRAM, "", 1);
    while (!check(END_OF_FILE)) {
        program->children.push_back(parseFunction());
    }
    return program;
}

// function := "int" IDENT "(" [ "int" IDENT { "," "int" IDENT } ] ")" block
unique_ptr<Node> Parser::parseFunction() {
    expect(INT_KW, "expected 'int' at start of function");
    Token name = expect(IDENT, "expected function name");
    auto func = makeNode(FUNCTION, name.text, name.line);

    expect(LPAREN, "expected '(' after function name");
    if (!check(RPAREN)) {
        do {
            if (check(COMMA)) pos++;
            expect(INT_KW, "expected 'int' before parameter name");
            Token param = expect(IDENT, "expected parameter name");
            func->children.push_back(makeNode(PARAM, param.text, param.line));
        } while (check(COMMA));
    }
    expect(RPAREN, "expected ')' after parameters");

    func->children.push_back(parseBlock());
    return func;
}

// block := "{" statement* "}"
unique_ptr<Node> Parser::parseBlock() {
    Token open = expect(LBRACE, "expected '{'");
    auto block = makeNode(BLOCK, "", open.line);
    while (!check(RBRACE)) {
        if (check(END_OF_FILE)) expect(RBRACE, "expected '}' before end of file");
        block->children.push_back(parseStatement());
    }
    expect(RBRACE, "expected '}'");
    return block;
}

unique_ptr<Node> Parser::parseStatement() {
    int line = current().line;

    // int x = 5;   or   int x;
    if (check(INT_KW)) {
        pos++;
        Token name = expect(IDENT, "expected variable name after 'int'");
        auto decl = makeNode(VAR_DECL, name.text, name.line);
        if (check(ASSIGN)) {
            pos++;
            decl->children.push_back(parseExpression());
        }
        expect(SEMI, "expected ';' after variable declaration");
        return decl;
    }

    // if (cond) { ... } else { ... }
    if (check(IF)) {
        pos++;
        auto node = makeNode(IF_STMT, "", line);
        expect(LPAREN, "expected '(' after 'if'");
        node->children.push_back(parseExpression());
        expect(RPAREN, "expected ')' after condition");
        node->children.push_back(parseBlock());
        if (check(ELSE)) {
            pos++;
            node->children.push_back(parseBlock());
        }
        return node;
    }

    // while (cond) { ... }
    if (check(WHILE)) {
        pos++;
        auto node = makeNode(WHILE_STMT, "", line);
        expect(LPAREN, "expected '(' after 'while'");
        node->children.push_back(parseExpression());
        expect(RPAREN, "expected ')' after condition");
        node->children.push_back(parseBlock());
        return node;
    }

    // return expr;
    if (check(RETURN)) {
        pos++;
        auto node = makeNode(RETURN_STMT, "", line);
        node->children.push_back(parseExpression());
        expect(SEMI, "expected ';' after return value");
        return node;
    }

    // x = expr;   (an identifier followed by '=')
    if (check(IDENT) && tokens[pos + 1].type == ASSIGN) {
        Token name = tokens[pos];
        pos += 2;
        auto node = makeNode(ASSIGN_STMT, name.text, line);
        node->children.push_back(parseExpression());
        expect(SEMI, "expected ';' after assignment");
        return node;
    }

    // anything else: an expression on its own, like  print(x);
    auto node = makeNode(EXPR_STMT, "", line);
    node->children.push_back(parseExpression());
    expect(SEMI, "expected ';' after expression");
    return node;
}

// Each level calls the next-higher level for its operands, so * and / end up
// deeper in the tree than + and -, which is what makes them happen first.

unique_ptr<Node> Parser::parseExpression() {
    auto left = parseAdditive();
    while (check(EQ) || check(NEQ) || check(LT) || check(GT) || check(LE) || check(GE)) {
        Token op = tokens[pos++];
        auto node = makeNode(BINARY, op.text, op.line);
        node->children.push_back(move(left));
        node->children.push_back(parseAdditive());
        left = move(node);
    }
    return left;
}

unique_ptr<Node> Parser::parseAdditive() {
    auto left = parseTerm();
    while (check(PLUS) || check(MINUS)) {
        Token op = tokens[pos++];
        auto node = makeNode(BINARY, op.text, op.line);
        node->children.push_back(move(left));
        node->children.push_back(parseTerm());
        left = move(node);
    }
    return left;
}

unique_ptr<Node> Parser::parseTerm() {
    auto left = parsePrimary();
    while (check(STAR) || check(SLASH)) {
        Token op = tokens[pos++];
        auto node = makeNode(BINARY, op.text, op.line);
        node->children.push_back(move(left));
        node->children.push_back(parsePrimary());
        left = move(node);
    }
    return left;
}

unique_ptr<Node> Parser::parsePrimary() {
    Token tok = current();

    if (check(NUMBER)) {
        pos++;
        return makeNode(NUMBER_LIT, tok.text, tok.line);
    }

    if (check(IDENT)) {
        pos++;
        // a name followed by '(' is a function call
        if (check(LPAREN)) {
            pos++;
            auto call = makeNode(CALL, tok.text, tok.line);
            if (!check(RPAREN)) {
                call->children.push_back(parseExpression());
                while (check(COMMA)) {
                    pos++;
                    call->children.push_back(parseExpression());
                }
            }
            expect(RPAREN, "expected ')' after arguments");
            return call;
        }
        return makeNode(VARIABLE, tok.text, tok.line);
    }

    if (check(LPAREN)) {
        pos++;
        auto inner = parseExpression();
        expect(RPAREN, "expected ')'");
        return inner;
    }

    expect(NUMBER, "expected a value");  // always fails, produces the error message
    return nullptr;
}

string nodeName(NodeType type) {
    switch (type) {
        case PROGRAM: return "Program";
        case FUNCTION: return "Function";
        case PARAM: return "Param";
        case BLOCK: return "Block";
        case VAR_DECL: return "VarDecl";
        case ASSIGN_STMT: return "Assign";
        case IF_STMT: return "If";
        case WHILE_STMT: return "While";
        case RETURN_STMT: return "Return";
        case EXPR_STMT: return "ExprStmt";
        case BINARY: return "Binary";
        case NUMBER_LIT: return "Number";
        case VARIABLE: return "Variable";
        case CALL: return "Call";
    }
    return "?";
}

void printTree(const Node* node, int depth) {
    cout << string(depth * 2, ' ') << nodeName(node->type);
    if (!node->value.empty()) cout << " " << node->value;
    cout << "\n";
    for (const auto& child : node->children) printTree(child.get(), depth + 1);
}
