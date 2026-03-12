#include <cctype>
#include "Lexer.h"

Lexer::Lexer(const std::string& source)
    : source_(source), pos_(0), line_(1), column_(1)
{}


// helpers de navegação (as funções mais simples, base de tudo)
char Lexer::current() const {
    if (isAtEnd()) return '\0';
    return source_[pos_];
}

char Lexer::peek() const {
    if (pos_ + 1 >= source_.size()) return '\0';
    return source_[pos_ + 1];
}

char Lexer::advance() {
    char c = source_[pos_++];
    if (c == '\n') { line_++; column_ = 1; }
    else           { column_++; }
    return c;
}

bool Lexer::isAtEnd() const {
    return pos_ >= source_.size();
}
// Fim dos Helpers

//Pular espaços e comentários

void Lexer::skipWhitespace() {
    while (!isAtEnd() && std::isspace((unsigned char)current()))
        advance();
}

void Lexer::skipComments() {
    // comentário de linha: // até o fim da linha
    if (current() == '/' && peek() == '/') {
        advance(); advance();
        while (!isAtEnd() && current() != '\n')
            advance();
        return;
    }
    // comentário de bloco: /* até */
    if (current() == '/' && peek() == '*') {
        int startLine = line_;
        advance(); advance();
        while (!isAtEnd()) {
            if (current() == '*' && peek() == '/') {
                advance(); advance();
                return;
            }
            advance();
        }
        errors_.push_back({ "Comentário não fechado", startLine, 1 });
    }
}
//Fim de Pular espaços e comentários

//O loop principal tokenize()

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (true) {
        // pula espaços e comentários repetidamente
        bool skipped = true;
        while (skipped) {
            skipped = false;
            size_t b1 = pos_;
            skipWhitespace();
            if (pos_ != b1) skipped = true;

            size_t b2 = pos_;
            if (!isAtEnd() && current() == '/' &&
                (peek() == '/' || peek() == '*')) {
                skipComments();
                if (pos_ != b2) skipped = true;
            }
        }

        // chegou no fim do arquivo
        if (isAtEnd()) {
            tokens.emplace_back(TokenType::END_OF_FILE, "EOF", line_, column_);
            break;
        }

        // decide qual scanner usar
        char c = current();

        if (std::isalpha((unsigned char)c) || c == '_')
            tokens.push_back(scanIdentifierOrKeyword());
        else if (std::isdigit((unsigned char)c))
            tokens.push_back(scanNumber());
        else if (c == '"')
            tokens.push_back(scanString());
        else
            tokens.push_back(scanSymbol());
    }

    return tokens;
}
//Fim do loop principal

//Scanner de identificadores e keywords
Token Lexer::scanIdentifierOrKeyword() {
    int startLine = line_, startCol = column_;
    std::string lexeme;

    while (!isAtEnd() &&
           (std::isalnum((unsigned char)current()) || current() == '_'))
        lexeme += advance();

    TokenType type = classifyKeyword(lexeme);
    return Token(type, lexeme, startLine, startCol);
}

TokenType Lexer::classifyKeyword(const std::string& word) const {
    static const std::unordered_map<std::string, TokenType> KW = {
        { "int",    TokenType::KW_INT    },
        { "float",  TokenType::KW_FLOAT  },
        { "bool",   TokenType::KW_BOOL   },
        { "string", TokenType::KW_STRING },
        { "if",     TokenType::KW_IF     },
        { "else",   TokenType::KW_ELSE   },
        { "while",  TokenType::KW_WHILE  },
        { "print",  TokenType::KW_PRINT  },
        { "return", TokenType::KW_RETURN },
        { "true",   TokenType::LIT_TRUE  },
        { "false",  TokenType::LIT_FALSE },
    };
    auto it = KW.find(word);
    if (it != KW.end()) return it->second;
    return TokenType::IDENTIFIER;
}
//Fim do scanner de identificadores e keywords

//Scanner de números
Token Lexer::scanNumber() {
    int startLine = line_, startCol = column_;
    std::string lexeme;
    TokenType   type = TokenType::LIT_INT;

    while (!isAtEnd() && std::isdigit((unsigned char)current()))
        lexeme += advance();

    if (!isAtEnd() && current() == '.' &&
        std::isdigit((unsigned char)peek())) {
        type = TokenType::LIT_FLOAT;
        lexeme += advance();
        while (!isAtEnd() && std::isdigit((unsigned char)current()))
            lexeme += advance();
    }

    return Token(type, lexeme, startLine, startCol);
}
//Fim do scanner de números

//Scanner de strings
Token Lexer::scanString() {
    int startLine = line_, startCol = column_;
    advance(); // consome a aspa de abertura "
    std::string lexeme;

    while (!isAtEnd() && current() != '"') {
        if (current() == '\n') {
            errors_.push_back({ "String não fechada", startLine, startCol });
            return Token(TokenType::LIT_STRING, lexeme, startLine, startCol);
        }
        if (current() == '\\') {
            advance();
            if (isAtEnd()) break;
            switch (current()) {
                case 'n':  lexeme += '\n'; break;
                case 't':  lexeme += '\t'; break;
                case '\\': lexeme += '\\'; break;
                case '"':  lexeme += '"';  break;
                default:   lexeme += current();
            }
        } else {
            lexeme += current();
        }
        advance();
    }

    if (!isAtEnd()) advance(); // consome a aspa de fechamento "
    return Token(TokenType::LIT_STRING, lexeme, startLine, startCol);
}
//Fim do scanner de strings

//Scanner de símbolos
Token Lexer::scanSymbol() {
    int  startLine = line_, startCol = column_;
    char c = advance();

    switch (c) {
        case '=':
            if (!isAtEnd() && current() == '=') { advance(); return Token(TokenType::OP_EQ,     "==", startLine, startCol); }
            return Token(TokenType::OP_ASSIGN, "=",  startLine, startCol);
        case '!':
            if (!isAtEnd() && current() == '=') { advance(); return Token(TokenType::OP_NEQ,    "!=", startLine, startCol); }
            return Token(TokenType::OP_NOT,    "!",  startLine, startCol);
        case '<':
            if (!isAtEnd() && current() == '=') { advance(); return Token(TokenType::OP_LE,     "<=", startLine, startCol); }
            return Token(TokenType::OP_LT,     "<",  startLine, startCol);
        case '>':
            if (!isAtEnd() && current() == '=') { advance(); return Token(TokenType::OP_GE,     ">=", startLine, startCol); }
            return Token(TokenType::OP_GT,     ">",  startLine, startCol);
        case '&':
            if (!isAtEnd() && current() == '&') { advance(); return Token(TokenType::OP_AND,    "&&", startLine, startCol); }
            return makeError("Use '&&' para AND lógico", c);
        case '|':
            if (!isAtEnd() && current() == '|') { advance(); return Token(TokenType::OP_OR,     "||", startLine, startCol); }
            return makeError("Use '||' para OR lógico", c);
        case '+': return Token(TokenType::OP_PLUS,    "+", startLine, startCol);
        case '-': return Token(TokenType::OP_MINUS,   "-", startLine, startCol);
        case '*': return Token(TokenType::OP_STAR,    "*", startLine, startCol);
        case '/': return Token(TokenType::OP_SLASH,   "/", startLine, startCol);
        case '%': return Token(TokenType::OP_PERCENT, "%", startLine, startCol);
        case '(': return Token(TokenType::LPAREN,     "(", startLine, startCol);
        case ')': return Token(TokenType::RPAREN,     ")", startLine, startCol);
        case '{': return Token(TokenType::LBRACE,     "{", startLine, startCol);
        case '}': return Token(TokenType::RBRACE,     "}", startLine, startCol);
        case ';': return Token(TokenType::SEMICOLON,  ";", startLine, startCol);
        case ',': return Token(TokenType::COMMA,      ",", startLine, startCol);
        default:  return makeError("Caractere não reconhecido", c);
    }
}

Token Lexer::makeError(const std::string& msg, char badChar) {
    errors_.push_back({ msg, line_, column_ - 1 });
    return Token(TokenType::UNKNOWN, std::string(1, badChar), line_, column_ - 1);
}
//Fim do Scanner de simbolo