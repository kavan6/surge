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

int Parser::getBindingPower(TokenType type)
{
    switch (type)
    {
        case TokenType::add:
            {
                return BINDINGPOWER_ADD;
            }
        case TokenType::sub:
            {
                return BINDINGPOWER_SUB;
            }
        case TokenType::mul:
            {
                return BINDINGPOWER_MUL;
            }
        case TokenType::div:
            {
                return BINDINGPOWER_DIV;
            }
        default:
            return BINDINGPOWER_DEFAULT;
    }
}

std::optional<NodeExpr*> Parser::parsePrimary()
{
    auto tok = peek();

    if (!tok.has_value())
    {
        std::cerr << "Unexpected token" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::optional<NodeExpr*> optNodeExpr;

    switch(tok.value().getType())
    {
        case TokenType::int_lit:
            {
                NodeExprIntLit* nodeExprIntLit = _allocator.allocate<NodeExprIntLit>(
                    consume()
                );

                NodeExpr* nodeExpr = _allocator.allocate<NodeExpr>(
                    nodeExprIntLit
                );
                optNodeExpr.emplace(nodeExpr);

                return optNodeExpr;
            }
        case TokenType::ident:
            {
                NodeExprIdent* nodeExprIdent = _allocator.allocate<NodeExprIdent>(
                    consume()
                );

                NodeExpr* nodeExpr = _allocator.allocate<NodeExpr>(
                    nodeExprIdent
                );
                optNodeExpr.emplace(nodeExpr);

                return optNodeExpr;
            }
        case TokenType::open_paren:
            {
                auto nodeExpr = parseExpr(0);                
                
                return nodeExpr;
            }
        default:
            {
                std::cerr << "Unexpected token" << std::endl;
                exit(EXIT_FAILURE);
            }
    }
}

std::optional<NodeExpr*> Parser::parseExpr(int minBindingPower)
{
    std::optional<NodeExpr*> lhs = parsePrimary();

    while(true)
    {
        auto tok = peek();
        if (!tok || !tok.has_value()) break;

        int bindingPower = getBindingPower(tok.value().getType());
        if (bindingPower < minBindingPower) break;

        auto op = consume();

        std::optional<NodeExpr*> rhs = parseExpr(bindingPower + 1);

        NodeBinExpr* nodeBinExpr = _allocator.allocate<NodeBinExpr>(
            lhs.value(),
            rhs.value(),
            op.getType()
        );

        NodeExpr* nodeExpr = _allocator.allocate<NodeExpr>(
            nodeBinExpr
        );
        lhs.emplace(nodeExpr);
    }

    return lhs;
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