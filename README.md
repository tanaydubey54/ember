# Ember

A small compiler front end for a C subset, written in C++.
It reads a source file and runs three stages: **lexing**, **parsing** and **semantic analysis**.

## Supported Subset 
- Type: `int`
- Functions with parameters, `return`
- Variables, assignment, `if`/`else`, `while`
- Operators: `+ - * /` and `== != < > <= >=`
- `//` comments

## Build and run

```
g++ -std=c++17 *.cpp -o ember
./ember examples/test.c
./ember examples/test.c --tokens   # show the tokens
./ember examples/test.c --ast      # show the syntax tree
```

## How it works

| Stage | File | What it does |
|---|---|---|
| Lexer | `lexer.cpp` | Turns the source text into tokens (`int`, `x`, `=`, `10`, `;`) |
| Parser | `parser.cpp` | Builds a syntax tree from the tokens using recursive descent |
| Semantic analysis | `semantic.cpp` | Checks for undeclared or duplicate variables, undefined functions, wrong argument counts and a missing `main` |

Operator precedence comes from the parser's structure: `parseExpression` (comparisons) calls `parseAdditive` (`+ -`), which calls `parseTerm` (`* /`). Each level handles one group of operators and builds the tree so that `*` and `/` happen before `+` and `-`.

Lexer and parser errors stop at the first problem. The semantic analyser collects every error it finds.

## Future Scope

- Code generation (walk the tree and output assembly)
- More types (`char`, `bool`)
- Report more than one syntax error per run
