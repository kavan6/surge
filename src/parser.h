#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <optional>
#include <iostream>

#include "token.h"
#include "node.h"

class Parser
{
private:
    const std::vector<Token> tokens;

    size_t index{ 0 };

    [[nodiscard]] const std::optional<Token> peek(int offset = 0) const;

    const Token consume();

public:
    inline explicit Parser(const std::vector<Token>& TOKENS) : tokens(std::move(TOKENS)) {}

    std::optional<NodeExpr> parseExpr();

    std::optional<NodeStmt> parseStmt();

    std::optional<NodeProg> parseProg();
};

#endif