#pragma once

#include <string>
#include <vector>
#include "Token.h"

struct LexError {
    std::string message;
    int         line;
    int         column;
};

class Lexer {
public:
    explicit Lexer(const std::string& source);

    std::vector<Token> tokenize();

    const std::vector<LexError>& errors() const { return errors_; }
    bool hasErrors() const { return !errors_.empty(); }

private:
    std::string           source_;
    size_t                pos_;
    int                   line_;
    int                   column_;
    std::vector<LexError> errors_;

    char current() const;
    char peek()    const;
    char advance();
    bool isAtEnd() const;

    void skipWhitespace();
    void skipComments();

    Token scanIdentifierOrKeyword();
    Token scanNumber();
    Token scanString();
    Token scanSymbol();

    TokenType classifyKeyword(const std::string& word) const;
    Token     makeError(const std::string& msg, char badChar);
};