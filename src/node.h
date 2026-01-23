#ifndef NODE_H
#define NODE_H

#include <variant>
#include <vector>

#include "token.h"

struct NodeExpr;

struct NodeBinExpr
{
    NodeExpr* lhs;
    NodeExpr* rhs;

    TokenType op;

    inline explicit NodeBinExpr(NodeExpr* LHS, NodeExpr* RHS, TokenType OP)
        : lhs(std::move(LHS))
        , rhs(std::move(RHS))
        , op(OP) {}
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
    std::variant<NodeExprIdent*, NodeExprIntLit*, NodeBinExpr*> var;

    inline explicit NodeExpr(NodeExprIntLit* LIT) : var(std::move(LIT)) {}

    inline explicit NodeExpr(NodeExprIdent* IDENT) : var(std::move(IDENT)) {}

    inline explicit NodeExpr(NodeBinExpr* BIN) : var(std::move(BIN)) {}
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