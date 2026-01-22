#include "token.h"

Token::Token(TokenType t, std::optional<std::string> v) : type(t), value(v) {}

Token::Token(TokenType t) : type(t), value(std::nullopt) {}

const TokenType Token::getType() const
{ 
    return type; 
}

std::optional<std::string> Token::getValue() const
{
    return value.value();
}