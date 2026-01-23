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

std::optional<NodeExpr*> Parser::parseExpr()
{
    if (peek().has_value() && peek().value().getType() == TokenType::int_lit)
    {
        NodeExprIntLit* nodeExprIntLit = _allocator.allocate<NodeExprIntLit>(
            consume()
        );

        NodeExpr* nodeExpr = _allocator.allocate<NodeExpr>(
            nodeExprIntLit
        );

        return nodeExpr;
    }
    else if (peek().has_value() && peek().value().getType() == TokenType::ident)
    {
        NodeExprIdent* nodeExprIdent = _allocator.allocate<NodeExprIdent>(
            consume()
        );

        NodeExpr* nodeExpr = _allocator.allocate<NodeExpr>(
            nodeExprIdent
        );

        return nodeExpr;
    }
    else
    {
        return std::nullopt;
    }
}

std::optional<NodeStmt*> Parser::parseStmt()
{
    if (peek().has_value() && peek().value().getType() == TokenType::_exit && 
        peek(1).has_value() && peek(1).value().getType() == TokenType::open_paren)
    {
        consume();
        consume();
        std::optional<NodeStmtExit*> optStmtExit;
        if (auto exprNode = parseExpr())
        {
            NodeStmtExit* nodeStmtExit = _allocator.allocate<NodeStmtExit>(
                exprNode.value()
            );
            optStmtExit.emplace(nodeStmtExit);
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
        NodeStmt* nodeStmt = _allocator.allocate<NodeStmt>(
            optStmtExit.value()
        );

        return nodeStmt;
    }
    else if (peek().has_value() && peek().value().getType() == TokenType::let &&
             peek(1).has_value() && peek(1).value().getType() == TokenType::ident &&
             peek(2).has_value() && peek(2).value().getType() == TokenType::eq)
    {
        consume();

        Token ident = consume();

        consume();

        std::optional<NodeStmtLet*> optStmtLet;
        if (auto exprNode = parseExpr())
        {
            NodeStmtLet* nodeStmtLet = _allocator.allocate<NodeStmtLet>(
                ident,
                exprNode.value()
            );
            optStmtLet.emplace(nodeStmtLet);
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
        
        NodeStmt* nodeStmt = _allocator.allocate<NodeStmt>(
            optStmtLet.value()
        );

        return nodeStmt;
    }
    else
    {
        return std::nullopt;
    }
}

std::optional<NodeProg*> Parser::parseProg()
{
    std::vector<NodeStmt*> stmts;
    NodeProg* nodeProg = _allocator.allocate<NodeProg>(
        stmts
    );

    while (peek().has_value())
    {
        if (auto stat = parseStmt())
        {
            nodeProg->stmts.push_back(stat.value());
        }
        else
        {
            std::cerr << "Invalid statement" << std::endl;
            exit(EXIT_FAILURE);
        } 
    }
    return nodeProg;
}