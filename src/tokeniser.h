#ifndef TOKENISER_H
#define TOKENISER_H

#include <string>
#include <vector>
#include <iostream>
#include <optional>

#include "token.h"

class Tokeniser
{
private:
    const std::string source;

    size_t index {0};
    size_t lineIndex {1};

    [[nodiscard]] const std::optional<char> peek(int offset = 0) const; 

    const char consume();
public:
    inline explicit Tokeniser(const std::string& SOURCE) : source{std::move(SOURCE)} {}

    std::vector<Token> tokenise();
};

#endif