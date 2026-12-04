#include "semantic.h"

void Analyzer::error(int line, const string& message) {
    errors.push_back("line " + to_string(line) + ": " + message);
}

void Analyzer::declareVariable(const string& name, int line) {
    // only the current scope matters: an inner block may reuse an outer name
    if (scopes.back().count(name)) {
        error(line, "variable '" + name + "' is already declared in this scope");
    }
    scopes.back().insert(name);
}

bool Analyzer::isDeclared(const string& name) {
    for (const auto& scope : scopes) {
        if (scope.count(name)) return true;
    }
    return false;
}

vector<string> Analyzer::analyze(const Node* program) {
    // Pass 1: record every function, so functions can call ones defined later.
    for (const auto& func : program->children) {
        if (functions.count(func->value)) {
            error(func->line, "function '" + func->value + "' is defined twice");
        }
        int paramCount = (int)func->children.size() - 1;  // last child is the body
        functions[func->value] = paramCount;
    }

    if (!functions.count("main")) {
        error(1, "no 'main' function");
    }

    // Pass 2: check each function body.
    for (const auto& func : program->children) {
        checkFunction(func.get());
    }
    return errors;
}

void Analyzer::checkFunction(const Node* func) {
    scopes.push_back({});
    // all children except the last are parameters
    for (size_t i = 0; i + 1 < func->children.size(); i++) {
        declareVariable(func->children[i]->value, func->children[i]->line);
    }
    checkBlock(func->children.back().get());
    scopes.pop_back();
}

void Analyzer::checkBlock(const Node* block) {
    scopes.push_back({});
    for (const auto& stmt : block->children) checkStatement(stmt.get());
    scopes.pop_back();
}

void Analyzer::checkStatement(const Node* stmt) {
    switch (stmt->type) {
        case VAR_DECL:
            if (!stmt->children.empty()) checkExpression(stmt->children[0].get());
            declareVariable(stmt->value, stmt->line);
            break;

        case ASSIGN_STMT:
            if (!isDeclared(stmt->value)) {
                error(stmt->line, "assignment to undeclared variable '" + stmt->value + "'");
            }
            checkExpression(stmt->children[0].get());
            break;

        case IF_STMT:
            checkExpression(stmt->children[0].get());
            checkBlock(stmt->children[1].get());
            if (stmt->children.size() == 3) checkBlock(stmt->children[2].get());
            break;

        case WHILE_STMT:
            checkExpression(stmt->children[0].get());
            checkBlock(stmt->children[1].get());
            break;

        case RETURN_STMT:
        case EXPR_STMT:
            checkExpression(stmt->children[0].get());
            break;

        default:
            break;
    }
}

void Analyzer::checkExpression(const Node* expr) {
    switch (expr->type) {
        case NUMBER_LIT:
            break;

        case VARIABLE:
            if (!isDeclared(expr->value)) {
                error(expr->line, "use of undeclared variable '" + expr->value + "'");
            }
            break;

        case BINARY:
            checkExpression(expr->children[0].get());
            checkExpression(expr->children[1].get());
            break;

        case CALL: {
            if (!functions.count(expr->value)) {
                error(expr->line, "call to undefined function '" + expr->value + "'");
            } else {
                int expected = functions[expr->value];
                int given = (int)expr->children.size();
                if (expected != given) {
                    error(expr->line, "function '" + expr->value + "' expects " + to_string(expected) +
                                          " argument(s) but got " + to_string(given));
                }
            }
            for (const auto& arg : expr->children) checkExpression(arg.get());
            break;
        }

        default:
            break;
    }
}
