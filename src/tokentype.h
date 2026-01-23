#ifndef TOKENTYPE_H
#define TOKENTYPE_H

constexpr int BINDINGPOWER_ADD = 10;
constexpr int BINDINGPOWER_SUB = 10;
constexpr int BINDINGPOWER_MUL = 20;
constexpr int BINDINGPOWER_DIV = 20;
constexpr int BINDINGPOWER_DEFAULT = -1;

enum class TokenType
{
    _exit,
    _return,
    int_lit,
    semi,
    open_paren,
    close_paren,
    ident,
    let,
    eq,
    add,
    mul,
    sub,
    div
};

#endif