#include "main.h"

std::string getFileContent(const char* path) 
{
    std::stringstream contentStream;
    {
        std::fstream inputFile(path, std::ios::in);
        contentStream << inputFile.rdbuf();
    }
    return contentStream.str();
}

int main(int argc, const char* argv[]) 
{
    if (argc != 2)
    {
        std::cerr << "incorrect usage, missing argument input file" << std::endl;
        std::cerr << "correct usage is surge <file.sg>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string fileContent(getFileContent(argv[1]));

    Tokeniser tokeniser(std::move(fileContent));
    std::vector<Token> tokens{ tokeniser.tokenise() };
    
    Parser parser(std::move(tokens));
    std::optional<NodeProg* > prog = parser.parseProg();

    if (!prog.has_value())
    {
        std::cerr << "Invalid program" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    Generator generator{prog.value()};

    {
        std::fstream file("../out.asm", std::ios::out);
        file << generator.genProg();
    }

    return EXIT_SUCCESS;
}