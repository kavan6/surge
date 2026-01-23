#ifndef TOKEN_H
#define TOKEN_H

#define SEMI_COLON ';'
#define NEW_LINE '\n'
#define OPEN_PAREN '('
#define CLOSE_PAREN ')'
#define EQUALS '='
#define ADD '+'
#define MUL '*'
#define SUB '-'
#define DIV '/'

#include <string>
#include <optional>

#include "tokenType.h"

class Token
{
private:
    TokenType type;
    std::optional<std::string> value;
public:
    Token(TokenType t, std::optional<std::string> v);
    Token(TokenType t);
    const TokenType getType() const;
    std::optional<std::string> getValue() const;
};

#endif