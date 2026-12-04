#include "lexer.h"
#include <cctype>
#include <stdexcept>

vector<Token> tokenize(const string& src) {
    vector<Token> tokens;
    int line = 1;
    size_t i = 0;

    while (i < src.size()) {
        char c = src[i];

        // whitespace (\r handles Windows line endings)
        if (c == ' ' || c == '\t' || c == '\r') { i++; continue; }
        if (c == '\n') { line++; i++; continue; }

        // comments: // until end of line
        if (c == '/' && i + 1 < src.size() && src[i + 1] == '/') {
            while (i < src.size() && src[i] != '\n') i++;
            continue;
        }

        // numbers
        if (isdigit(c)) {
            string num;
            while (i < src.size() && isdigit(src[i])) num += src[i++];
            tokens.push_back({NUMBER, num, line});
            continue;
        }

        // identifiers and keywords
        if (isalpha(c) || c == '_') {
            string word;
            while (i < src.size() && (isalnum(src[i]) || src[i] == '_')) word += src[i++];

            TokenType type = IDENT;
            if (word == "int") type = INT_KW;
            else if (word == "if") type = IF;
            else if (word == "else") type = ELSE;
            else if (word == "while") type = WHILE;
            else if (word == "return") type = RETURN;

            tokens.push_back({type, word, line});
            continue;
        }

        // two-character operators: look at the next character too
        char next = (i + 1 < src.size()) ? src[i + 1] : '\0';
        if (c == '=' && next == '=') { tokens.push_back({EQ, "==", line}); i += 2; continue; }
        if (c == '!' && next == '=') { tokens.push_back({NEQ, "!=", line}); i += 2; continue; }
        if (c == '<' && next == '=') { tokens.push_back({LE, "<=", line}); i += 2; continue; }
        if (c == '>' && next == '=') { tokens.push_back({GE, ">=", line}); i += 2; continue; }

        // single-character tokens
        TokenType type;
        switch (c) {
            case '+': type = PLUS; break;
            case '-': type = MINUS; break;
            case '*': type = STAR; break;
            case '/': type = SLASH; break;
            case '=': type = ASSIGN; break;
            case '<': type = LT; break;
            case '>': type = GT; break;
            case '(': type = LPAREN; break;
            case ')': type = RPAREN; break;
            case '{': type = LBRACE; break;
            case '}': type = RBRACE; break;
            case ',': type = COMMA; break;
            case ';': type = SEMI; break;
            default:
                throw runtime_error("line " + to_string(line) + ": unexpected character '" + string(1, c) + "'");
        }
        tokens.push_back({type, string(1, c), line});
        i++;
    }

    tokens.push_back({END_OF_FILE, "", line});
    return tokens;
}

string tokenName(TokenType type) {
    switch (type) {
        case INT_KW: return "INT_KW";
        case IF: return "IF";
        case ELSE: return "ELSE";
        case WHILE: return "WHILE";
        case RETURN: return "RETURN";
        case IDENT: return "IDENT";
        case NUMBER: return "NUMBER";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case STAR: return "STAR";
        case SLASH: return "SLASH";
        case ASSIGN: return "ASSIGN";
        case EQ: return "EQ";
        case NEQ: return "NEQ";
        case LT: return "LT";
        case GT: return "GT";
        case LE: return "LE";
        case GE: return "GE";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case LBRACE: return "LBRACE";
        case RBRACE: return "RBRACE";
        case COMMA: return "COMMA";
        case SEMI: return "SEMI";
        case END_OF_FILE: return "EOF";
    }
    return "?";
}
