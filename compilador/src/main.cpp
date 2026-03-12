#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "Lexer.h"

static std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Erro: não foi possível abrir '" << path << "'\n";
        return "";
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <arquivo.src>\n";
        return 1;
    }

    std::string source = readFile(argv[1]);
    if (source.empty()) return 1;

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::cout << std::left
              << std::setw(5)  << "#"
              << std::setw(15) << "TIPO"
              << std::setw(20) << "LEXEMA"
              << std::setw(8)  << "LINHA"
              << "COLUNA\n";
    std::cout << std::string(55, '-') << "\n";

    int i = 0;
    for (const auto& tok : tokens) {
        std::cout << std::left
                  << std::setw(5)  << ++i
                  << std::setw(15) << tok.typeName()
                  << std::setw(20) << tok.lexeme
                  << std::setw(8)  << tok.line
                  << tok.column    << "\n";
    }

    if (lexer.hasErrors()) {
        std::cerr << "\nERROS LÉXICOS:\n";
        for (const auto& e : lexer.errors())
            std::cerr << "  linha " << e.line << ": " << e.message << "\n";
        return 1;
    }

    std::cout << "\nAnalise lexica concluida sem erros.\n";
    return 0;
}