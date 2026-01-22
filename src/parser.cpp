#include "parser.h"

const std::optional<Token> Parser::peek(int offset) const
{
    if (index + offset >= tokens.size())
        return std::nullopt;
    else
        return tokens.at(index + offset);  
}

const Token Parser::consume()
{
    const Token t {tokens.at(index)};
    ++index;
    return t;
}

std::optional<NodeExpr> Parser::parseExpr()
{
    if (peek().has_value() && peek().value().getType() == TokenType::int_lit)
    {
        return NodeExpr { NodeExprIntLit { consume() } };
    }
    else if (peek().has_value() && peek().value().getType() == TokenType::ident)
    {
        return NodeExpr { NodeExprIdent { consume() } };
    }
    else
    {
        return std::nullopt;
    }
}

std::optional<NodeStmt> Parser::parseStmt()
{
    if (peek().value().getType() == TokenType::_exit && 
        peek(1).has_value() && 
        peek(1).value().getType() == TokenType::open_paren)
    {
        consume();
        consume();
        std::optional<NodeStmtExit> stmtExit;
        if (auto exprNode = parseExpr())
        {
            stmtExit.emplace(exprNode.value());
        }
        else
        {
            std::cerr << "Invalid expression" << std::endl;
            exit(EXIT_FAILURE);
        }
        if (peek().has_value() && peek().value().getType() == TokenType::close_paren)
        {
            consume();
        }
        else
        {
            std::cerr << "Expected ')'" << std::endl;
            exit(EXIT_FAILURE); 
        }
        if (peek().has_value() && peek().value().getType() == TokenType::semi)
        {
            consume();
        }
        else
        {
            std::cerr << "Expected ';'" << std::endl;
            exit(EXIT_FAILURE);
        }
        return NodeStmt { stmtExit.value() };
    }
    else if (peek().has_value() && peek().value().getType() == TokenType::let &&
             peek(1).has_value() && peek(1).value().getType() == TokenType::ident &&
             peek(2).has_value() && peek(2).value().getType() == TokenType::eq)
    {
        consume();

        Token ident = consume();

        consume();

        std::optional<NodeStmtLet> stmtLet;
        if (auto exprNode = parseExpr())
        {
            stmtLet.emplace(NodeStmtLet{ ident, exprNode.value() });
        }
        else
        {
            std::cerr << "Invalid expression" << std::endl;
            exit(EXIT_FAILURE);
        }
        if (peek().has_value() && peek().value().getType() == TokenType::semi)
        {
            consume();
        }
        else
        {
            std::cerr << "Expected ';'" << std::endl;
            exit(EXIT_FAILURE);
        }
        return NodeStmt {stmtLet.value()};
    }
    else
    {
        return std::nullopt;
    }
}

std::optional<NodeProg> Parser::parseProg()
{
    std::vector<NodeStmt> stmts;
    NodeProg prog { stmts };
    while (peek().has_value())
    {
        if (auto stat = parseStmt())
        {
            prog.stmts.push_back(stat.value());
        }
        else
        {
            std::cerr << "Invalid statement" << std::endl;
            exit(EXIT_FAILURE);
        } 
    }
    return prog;
}