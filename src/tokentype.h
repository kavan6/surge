#ifndef TOKENTYPE_H
#define TOKENTYPE_H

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