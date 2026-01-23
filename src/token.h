#ifndef TOKEN_H
#define TOKEN_H

constexpr char SEMI_COLON = ';';
constexpr char NEW_LINE = '\n';
constexpr char OPEN_PAREN = '(';
constexpr char CLOSE_PAREN = ')';
constexpr char EQUALS = '=';
constexpr char ADDITION = '+';
constexpr char MULTIPLICATION = '*';
constexpr char SUBTRACTION = '-';
constexpr char DIVISION = '/';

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