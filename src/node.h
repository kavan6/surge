#ifndef NODE_H
#define NODE_H

#include <variant>
#include <vector>

#include "token.h"

struct NodeExpr;

struct NodeBinExprAdd
{
    NodeExpr* lhs;
    NodeExpr* rhs;

    inline explicit NodeBinExprAdd(NodeExpr* LHS, NodeExpr* RHS) 
        : lhs(std::move(LHS))
        , rhs(std::move(RHS)) {}
};

struct NodeBinExprMul
{
    NodeExpr* lhs;
    NodeExpr* rhs;

    inline explicit NodeBinExprMul(NodeExpr* LHS, NodeExpr* RHS) 
        : lhs(std::move(LHS))
        , rhs(std::move(RHS)) {}
};

struct NodeBinExpr
{
    std::variant<NodeBinExprAdd*, NodeBinExprMul*> var;

    inline explicit NodeBinExpr(NodeBinExprAdd* ADD) : var(std::move(ADD)) {}

    inline explicit NodeBinExpr(NodeBinExprMul* MUL) : var(std::move(MUL)) {}
};

struct NodeExprIntLit
{
    Token intLit;

    inline explicit NodeExprIntLit(Token TOKEN) : intLit(std::move(TOKEN)) {}
};

struct NodeExprIdent
{
    Token ident;

    inline explicit NodeExprIdent(Token TOKEN) : ident(std::move(TOKEN)) {}
};

struct NodeExpr
{
    std::variant<NodeExprIntLit*, NodeExprIdent*, NodeBinExpr*> var;

    inline explicit NodeExpr(NodeExprIntLit* LIT) : var(std::move(LIT)) {}

    inline explicit NodeExpr(NodeExprIdent* IDENT) : var(std::move(IDENT)) {}
};

struct NodeStmtExit
{
    NodeExpr* expr;

    inline explicit NodeStmtExit(NodeExpr* EXPR) : expr(std::move(EXPR)) {}
};

struct NodeStmtLet
{
    Token identifier;

    NodeExpr* expr;

    inline explicit NodeStmtLet(Token IDENTIFIER, NodeExpr* EXPR) : identifier(std::move(IDENTIFIER)), expr(std::move(EXPR)) {}
};

struct NodeStmt
{
    std::variant<NodeStmtExit*, NodeStmtLet*> var;

    inline explicit NodeStmt(NodeStmtExit* EXIT) : var(std::move(EXIT)) {}

    inline explicit NodeStmt(NodeStmtLet* LET) : var(std::move(LET)) {}
};

struct NodeProg
{
    std::vector<NodeStmt*> stmts;

    inline explicit NodeProg(std::vector<NodeStmt*>& STMTS) : stmts(std::move(STMTS)) {}
};

#endif