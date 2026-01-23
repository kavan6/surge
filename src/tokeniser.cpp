#include "tokeniser.h"

std::vector<Token> Tokeniser::tokenise()
{
    int lines {1};

    std::vector<Token> tokens;

    std::string buffer;

    while(peek().has_value())
    {
        if (std::isspace(peek().value()))
        {
            consume();
            continue;
        }
        else if (peek().value() == OPEN_PAREN)
        {
            consume();
            tokens.push_back(Token{TokenType::open_paren});
            continue;
        }
        else if (peek().value() == CLOSE_PAREN)
        {
            consume();
            tokens.push_back(Token{TokenType::close_paren});
            continue;
        }
        else if (peek().value() == SEMI_COLON)
        {
            consume();
            tokens.push_back(Token{TokenType::semi});
            continue;
        }
        else if (peek().value() == EQUALS)
        {
            consume();
            tokens.push_back(Token{TokenType::eq});
            continue;
        }
        else if (peek().value() == ADD)
        {
            consume();
            tokens.push_back(Token{TokenType::add});
            continue;
        }
        else if (peek().value() == MUL)
        {
            consume();
            tokens.push_back(Token{TokenType::mul});
            continue;
        }
        else if (peek().value() == SUB)
        {
            consume();
            tokens.push_back(Token{TokenType::sub});
            continue;
        }
        else if (peek().value() == DIV)
        {
            consume();
            tokens.push_back(Token{TokenType::div});
            continue;
        }
        else if (peek().value() == NEW_LINE)
        {
            consume();
            lineIndex = 1;
            lines++;
            continue;
        }
        else if (std::isdigit(peek().value()))
        {
            buffer.clear();
            buffer.push_back(consume());
            while (peek().has_value() && std::isdigit(peek().value()))
            {
                buffer.push_back(consume());
            }
            tokens.push_back(Token{TokenType::int_lit, buffer});
            buffer.clear();
            continue;
        }
        else if (std::isalpha(peek().value()))
        {
            buffer.clear();
            buffer.push_back(consume());
            while (peek().has_value() && std::isalnum(peek().value()))
            {
                buffer.push_back(consume());
            }
            if (buffer == "exit")
            {
                tokens.push_back(Token{TokenType::_exit});
                buffer.clear();
                continue;
            }
            else if (buffer == "let")
            {
                tokens.push_back(Token{TokenType::let});
                buffer.clear();
                continue;  
            } 
            else 
            {
                tokens.push_back(Token{TokenType::ident, buffer});
                buffer.clear();
                continue;            
            }
        }
        else
        {
            std::cerr << "ERROR 2: syntax at line " << lines << " position " << lineIndex << std::endl;
            exit(EXIT_FAILURE);  
        }
    }

    index = 0;
    return tokens;
}

const std::optional<char> Tokeniser::peek(int offset) const 
{
    if (index + offset >= source.length())
        return std::nullopt;
    else
        return source.at(index + offset);
}

const char Tokeniser::consume()
{
    const char c {source.at(index)};
    ++index;
    ++lineIndex;
    return c;
}
