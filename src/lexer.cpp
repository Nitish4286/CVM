#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& source)
    : m_source(source), m_pos(0), m_line(1) {}

bool Lexer::isAtEnd() const { return m_pos >= m_source.size(); }

char Lexer::peek() const { return isAtEnd() ? '\0' : m_source[m_pos]; }

char Lexer::advance() {
    char c = m_source[m_pos++];
    if (c == '\n') ++m_line;
    return c;
}

Token Lexer::makeToken(TokenType type, const std::string& value) const {
    return Token{type, value, m_line};
}

void Lexer::skipWhitespaceAndComments() {
    while (!isAtEnd()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            advance();
        } else if (c == '/' && m_pos + 1 < m_source.size() && m_source[m_pos+1] == '/') {
            while (!isAtEnd() && peek() != '\n') advance();
        } else {
            break;
        }
    }
}

Token Lexer::readNumber() {
    size_t start = m_pos;
    while (!isAtEnd() && std::isdigit(peek())) advance();
    return makeToken(TokenType::NUMBER, m_source.substr(start, m_pos - start));
}

Token Lexer::readString() {
    // Called after the opening '"' has been consumed
    std::string result;
    while (!isAtEnd() && peek() != '"') {
        char c = advance();
        if (c == '\\') {
            // simple escape sequences
            if (!isAtEnd()) {
                char esc = advance();
                switch (esc) {
                    case 'n':  result += '\n'; break;
                    case 't':  result += '\t'; break;
                    case '\\': result += '\\'; break;
                    case '"':  result += '"';  break;
                    default:   result += esc;   break;
                }
            }
        } else {
            result += c;
        }
    }
    if (!isAtEnd()) advance(); // consume closing '"'
    return makeToken(TokenType::STRING, result);
}

Token Lexer::readIdentifierOrKeyword() {
    size_t start = m_pos;
    while (!isAtEnd() && (std::isalnum(peek()) || peek() == '_')) advance();
    std::string word = m_source.substr(start, m_pos - start);
    if (word == "let")   return makeToken(TokenType::LET,        word);
    if (word == "if")    return makeToken(TokenType::IF,         word);
    if (word == "else")  return makeToken(TokenType::ELSE,       word);
    if (word == "while") return makeToken(TokenType::WHILE,      word);
    if (word == "print") return makeToken(TokenType::PRINT,      word);
    if (word == "input") return makeToken(TokenType::INPUT,      word);
    if (word == "true")  return makeToken(TokenType::BOOL_TRUE,  word);
    if (word == "false") return makeToken(TokenType::BOOL_FALSE, word);
    return makeToken(TokenType::IDENTIFIER, word);
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        skipWhitespaceAndComments();
        if (isAtEnd()) { tokens.push_back(makeToken(TokenType::END_OF_FILE, "")); break; }
        char c = peek();
        if (std::isdigit(c)) { tokens.push_back(readNumber()); continue; }
        if (std::isalpha(c) || c == '_') { tokens.push_back(readIdentifierOrKeyword()); continue; }
        if (c == '"') { advance(); tokens.push_back(readString()); continue; }
        advance();
        switch (c) {
            case '+': tokens.push_back(makeToken(TokenType::PLUS,      "+")); break;
            case '-': tokens.push_back(makeToken(TokenType::MINUS,     "-")); break;
            case '*': tokens.push_back(makeToken(TokenType::STAR,      "*")); break;
            case '/': tokens.push_back(makeToken(TokenType::SLASH,     "/")); break;
            case ';': tokens.push_back(makeToken(TokenType::SEMICOLON, ";")); break;
            case '(': tokens.push_back(makeToken(TokenType::LPAREN,    "(")); break;
            case ')': tokens.push_back(makeToken(TokenType::RPAREN,    ")")); break;
            case '{': tokens.push_back(makeToken(TokenType::LBRACE,    "{")); break;
            case '}': tokens.push_back(makeToken(TokenType::RBRACE,    "}")); break;
            case '<':
                if (!isAtEnd() && peek() == '=') { advance(); tokens.push_back(makeToken(TokenType::LESS_EQ,    "<=")); }
                else tokens.push_back(makeToken(TokenType::LESS,      "<"));
                break;
            case '>':
                if (!isAtEnd() && peek() == '=') { advance(); tokens.push_back(makeToken(TokenType::GREATER_EQ, ">=")); }
                else tokens.push_back(makeToken(TokenType::GREATER,   ">"));
                break;
            case '!':
                if (!isAtEnd() && peek() == '=') { advance(); tokens.push_back(makeToken(TokenType::NOT_EQ,     "!=")); }
                else tokens.push_back(makeToken(TokenType::UNKNOWN, "!"));
                break;
            case '=':
                if (!isAtEnd() && peek() == '=') { advance(); tokens.push_back(makeToken(TokenType::EQ_EQ, "==")); }
                else tokens.push_back(makeToken(TokenType::EQUALS, "="));
                break;
            default:
                tokens.push_back(makeToken(TokenType::UNKNOWN, std::string(1, c)));
                break;
        }
    }
    return tokens;
}
