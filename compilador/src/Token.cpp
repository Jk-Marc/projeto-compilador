#include "Token.h"

std::string tokenTypeName(TokenType t) {
    static const std::unordered_map<int, std::string> NAMES = {
        { (int)TokenType::END_OF_FILE,  "EOF"         },
        { (int)TokenType::KW_INT,       "KW_INT"      },
        { (int)TokenType::KW_FLOAT,     "KW_FLOAT"    },
        { (int)TokenType::KW_BOOL,      "KW_BOOL"     },
        { (int)TokenType::KW_STRING,    "KW_STRING"   },
        { (int)TokenType::KW_IF,        "KW_IF"       },
        { (int)TokenType::KW_ELSE,      "KW_ELSE"     },
        { (int)TokenType::KW_WHILE,     "KW_WHILE"    },
        { (int)TokenType::KW_PRINT,     "KW_PRINT"    },
        { (int)TokenType::KW_RETURN,    "KW_RETURN"   },
        { (int)TokenType::LIT_INT,      "LIT_INT"     },
        { (int)TokenType::LIT_FLOAT,    "LIT_FLOAT"   },
        { (int)TokenType::LIT_STRING,   "LIT_STRING"  },
        { (int)TokenType::LIT_TRUE,     "LIT_TRUE"    },
        { (int)TokenType::LIT_FALSE,    "LIT_FALSE"   },
        { (int)TokenType::IDENTIFIER,   "IDENTIFIER"  },
        { (int)TokenType::OP_PLUS,      "OP_PLUS"     },
        { (int)TokenType::OP_MINUS,     "OP_MINUS"    },
        { (int)TokenType::OP_STAR,      "OP_STAR"     },
        { (int)TokenType::OP_SLASH,     "OP_SLASH"    },
        { (int)TokenType::OP_PERCENT,   "OP_PERCENT"  },
        { (int)TokenType::OP_EQ,        "OP_EQ"       },
        { (int)TokenType::OP_NEQ,       "OP_NEQ"      },
        { (int)TokenType::OP_LT,        "OP_LT"       },
        { (int)TokenType::OP_GT,        "OP_GT"       },
        { (int)TokenType::OP_LE,        "OP_LE"       },
        { (int)TokenType::OP_GE,        "OP_GE"       },
        { (int)TokenType::OP_AND,       "OP_AND"      },
        { (int)TokenType::OP_OR,        "OP_OR"       },
        { (int)TokenType::OP_NOT,       "OP_NOT"      },
        { (int)TokenType::OP_ASSIGN,    "OP_ASSIGN"   },
        { (int)TokenType::LPAREN,       "LPAREN"      },
        { (int)TokenType::RPAREN,       "RPAREN"      },
        { (int)TokenType::LBRACE,       "LBRACE"      },
        { (int)TokenType::RBRACE,       "RBRACE"      },
        { (int)TokenType::SEMICOLON,    "SEMICOLON"   },
        { (int)TokenType::COMMA,        "COMMA"       },
        { (int)TokenType::UNKNOWN,      "UNKNOWN"     },
    };

    auto it = NAMES.find((int)t);
    return (it != NAMES.end()) ? it->second : "???";
}

std::string Token::typeName() const {
    return tokenTypeName(type);
}