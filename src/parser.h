#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <optional>
#include <iostream>

#include "token.h"
#include "node.h"
#include "arena.h"

class Parser
{
private:
    const std::vector<Token> tokens;

    size_t index{ 0 };

    [[nodiscard]] const std::optional<Token> peek(int offset = 0) const;

    const Token consume();

    int getBindingPower(TokenType type);

    ArenaAllocator _allocator;

public:
    inline explicit Parser(const std::vector<Token>& TOKENS) 
        : tokens(std::move(TOKENS))
        , _allocator(1024 * 1024 * 4) // 4mb
        {}

    std::optional<NodeExpr*> parsePrimary();

    std::optional<NodeExpr*> parseExpr(int minBindingPower = 0);

    std::optional<NodeStmt*> parseStmt();

    std::optional<NodeProg*> parseProg();
};

#endif