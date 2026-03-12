#pragma once

#include <string> 
#include <unordered_map>

enum class TokenType {
    END_OF_FILE,

    // palavras-chave
    KW_INT,
    KW_FLOAT,
    KW_BOOL,
    KW_STRING,
    KW_IF,
    KW_ELSE,
    KW_WHILE,
    KW_PRINT,
    KW_RETURN,

    // literais
    LIT_INT,
    LIT_FLOAT,
    LIT_STRING,
    LIT_TRUE,
    LIT_FALSE,

    // identificador (nome de variável)
    IDENTIFIER,

    // operadores aritméticos
    OP_PLUS,
    OP_MINUS,
    OP_STAR,
    OP_SLASH,
    OP_PERCENT,

    // operadores relacionais
    OP_EQ,
    OP_NEQ,
    OP_LT,
    OP_GT,
    OP_LE,
    OP_GE,

    // operadores lógicos
    OP_AND,
    OP_OR,
    OP_NOT,

    // atribuição
    OP_ASSIGN,

    // delimitadores
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,
    COMMA,

    // erro
    UNKNOWN
};

struct Token {
    TokenType   type;
    std::string lexeme;
    int         line;
    int         column;

    Token(TokenType t, const std::string& lex, int ln, int col)
        : type(t), lexeme(lex), line(ln), column(col) {}

    std::string typeName() const;
};

std::string tokenTypeName(TokenType t);