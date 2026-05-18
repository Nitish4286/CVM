#pragma once
#include <string>
#include <vector>

// ─────────────────────────────────────────────
//  All token types recognised by the CVM++ lexer
// ─────────────────────────────────────────────
enum class TokenType {
    // Literals
    NUMBER,        // integer literal, e.g. 42
    STRING,        // string literal, e.g. "hello"
    BOOL_TRUE,     // keyword  true
    BOOL_FALSE,    // keyword  false

    // Names
    IDENTIFIER,    // user-defined name, e.g. x

    // Arithmetic / comparison operators
    PLUS,          // +
    MINUS,         // -
    STAR,          // *
    SLASH,         // /
    EQ_EQ,         // ==
    NOT_EQ,        // !=
    LESS,          // <
    LESS_EQ,       // <=
    GREATER,       // >
    GREATER_EQ,    // >=

    // Assignment
    EQUALS,        // =

    // Punctuation
    SEMICOLON,     // ;
    LPAREN,        // (
    RPAREN,        // )
    LBRACE,        // {
    RBRACE,        // }

    // Keywords
    LET,           // let
    IF,            // if
    ELSE,          // else
    WHILE,         // while
    PRINT,         // print
    INPUT,         // input

    // Sentinels
    END_OF_FILE,   // end of source
    UNKNOWN        // unrecognised character (no crash)
};

// ─────────────────────────────────────────────
//  A single token produced by the Lexer
// ─────────────────────────────────────────────
struct Token {
    TokenType   type;   // one of the enum values above
    std::string value;  // raw text as it appeared in source
    int         line;   // 1-based source line number
};

// ─────────────────────────────────────────────
//  Utility: human-readable name for a TokenType
//  (useful for debug output and error messages)
// ─────────────────────────────────────────────
inline std::string tokenTypeName(TokenType t) {
    switch (t) {
        case TokenType::NUMBER:      return "NUMBER";
        case TokenType::STRING:      return "STRING";
        case TokenType::BOOL_TRUE:   return "BOOL_TRUE";
        case TokenType::BOOL_FALSE:  return "BOOL_FALSE";
        case TokenType::IDENTIFIER:  return "IDENTIFIER";
        case TokenType::PLUS:        return "PLUS";
        case TokenType::MINUS:       return "MINUS";
        case TokenType::STAR:        return "STAR";
        case TokenType::SLASH:       return "SLASH";
        case TokenType::EQ_EQ:       return "EQ_EQ";
        case TokenType::NOT_EQ:      return "NOT_EQ";
        case TokenType::LESS:        return "LESS";
        case TokenType::LESS_EQ:     return "LESS_EQ";
        case TokenType::GREATER:     return "GREATER";
        case TokenType::GREATER_EQ:  return "GREATER_EQ";
        case TokenType::EQUALS:      return "EQUALS";
        case TokenType::SEMICOLON:   return "SEMICOLON";
        case TokenType::LPAREN:      return "LPAREN";
        case TokenType::RPAREN:      return "RPAREN";
        case TokenType::LBRACE:      return "LBRACE";
        case TokenType::RBRACE:      return "RBRACE";
        case TokenType::LET:         return "LET";
        case TokenType::IF:          return "IF";
        case TokenType::ELSE:        return "ELSE";
        case TokenType::WHILE:       return "WHILE";
        case TokenType::PRINT:       return "PRINT";
        case TokenType::INPUT:       return "INPUT";
        case TokenType::END_OF_FILE: return "END_OF_FILE";
        case TokenType::UNKNOWN:     return "UNKNOWN";
        default:                     return "?";
    }
}

// ─────────────────────────────────────────────
//  Lexer class – declared here, defined in lexer.cpp
// ─────────────────────────────────────────────
class Lexer {
public:
    // Construct with the full source string
    explicit Lexer(const std::string& source);

    // Run the lexer and return a flat list of tokens
    // (the final token is always END_OF_FILE)
    std::vector<Token> tokenize();

private:
    std::string m_source;   // raw source text
    size_t      m_pos;      // current read position
    int         m_line;     // current line number (1-based)

    // Internal helpers
    char        peek() const;
    char        advance();
    bool        isAtEnd() const;
    void        skipWhitespaceAndComments();
    Token       makeToken(TokenType type, const std::string& value) const;
    Token       readNumber();
    Token       readString();
    Token       readIdentifierOrKeyword();
};
