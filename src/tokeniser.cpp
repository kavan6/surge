#include "tokeniser.h"

std::vector<Token> Tokeniser::tokenise()
{
    int lines {1};

    std::vector<Token> tokens;

    std::string buffer;

    while(auto ch = peek())
    {
        char c = ch.value();

        if (std::isspace(c))
        {
            consume();
            continue;
        }

        switch(c)
        {
            case NEW_LINE:
                {
                    consume();
                    lineIndex = 1;
                    lines++;
                    continue;
                }
                break;
            case OPEN_PAREN:
                {
                    consume();
                    tokens.push_back(Token{TokenType::open_paren});
                    continue;
                }
                break;
            case CLOSE_PAREN:
                {
                    consume();
                    tokens.push_back(Token{TokenType::close_paren});
                    continue;
                }
                break;
            case SEMI_COLON:
                {
                    consume();
                    tokens.push_back(Token{TokenType::semi});
                    continue;
                }
                break;
            case EQUALS:
                {
                    consume();
                    tokens.push_back(Token{TokenType::eq}); 
                    continue;                  
                }
                break;
            case ADDITION:
                {
                    consume();
                    tokens.push_back(Token{TokenType::add});
                    continue;
                }
                break;
            case MULTIPLICATION:
                {
                    consume();
                    tokens.push_back(Token{TokenType::mul});
                    continue;
                }
                break;
            case SUBTRACTION:
                {
                    consume();
                    tokens.push_back(Token{TokenType::sub});
                    continue;
                }
                break;
            case DIVISION:
                {
                    consume();
                    tokens.push_back(Token{TokenType::div});
                    continue;
                }
                break;
            default:
                break;
        }

        if (std::isdigit(c))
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
        else if (std::isalpha(c))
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
