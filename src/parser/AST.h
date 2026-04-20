#pragma once
#include "../lexer/token.h" // Path check kar lena apne structure ke hisaab se
#include <string>
#include <vector>
#include <memory>

// Base class for all Expressions (things that return a value, like 5 + 3)
struct Expr {
    virtual ~Expr() = default;
};

struct LiteralExpr : Expr {
    Token value;
    LiteralExpr(Token value) : value(value) {}
};

struct BinaryExpr : Expr {
    std::unique_ptr<Expr> left;
    Token op;
    std::unique_ptr<Expr> right;
    BinaryExpr(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
        : left(std::move(left)), op(op), right(std::move(right)) {}
};

struct VariableExpr : Expr {
    Token name;
    VariableExpr(Token name) : name(name) {}
};

// Base class for all Statements (things that do an action, like print or let)
struct Stmt {
    virtual ~Stmt() = default;
};

struct PrintStmt : Stmt {
    std::unique_ptr<Expr> expression;
    PrintStmt(std::unique_ptr<Expr> expression) : expression(std::move(expression)) {}
};

struct LetStmt : Stmt {
    Token name;
    std::unique_ptr<Expr> initializer;
    LetStmt(Token name, std::unique_ptr<Expr> initializer) 
        : name(name), initializer(std::move(initializer)) {}
};