#pragma once
#include "lexer.h"
#include <string>
#include <vector>
#include <memory>

// ── AST Node Base ──────────────────────────────────────────────────────────────
struct ASTNode { virtual ~ASTNode() = default; virtual std::string typeName() const = 0; };
using ASTNodePtr = std::unique_ptr<ASTNode>;

// ── Leaf nodes ─────────────────────────────────────────────────────────────────
struct NumberLiteral : ASTNode {
    int value;
    explicit NumberLiteral(int v) : value(v) {}
    std::string typeName() const override { return "NumberLiteral"; }
};
struct BoolLiteral : ASTNode {
    bool value;
    explicit BoolLiteral(bool v) : value(v) {}
    std::string typeName() const override { return "BoolLiteral"; }
};
struct Identifier : ASTNode {
    std::string name;
    explicit Identifier(const std::string& n) : name(n) {}
    std::string typeName() const override { return "Identifier"; }
};
struct StringLiteral : ASTNode {
    std::string value;
    explicit StringLiteral(const std::string& v) : value(v) {}
    std::string typeName() const override { return "StringLiteral"; }
};
// Unary minus node
struct UnaryMinus : ASTNode {
    ASTNodePtr operand;
    explicit UnaryMinus(ASTNodePtr o) : operand(std::move(o)) {}
    std::string typeName() const override { return "UnaryMinus"; }
};

// ── Expression nodes ───────────────────────────────────────────────────────────
struct BinaryOp : ASTNode {
    ASTNodePtr left; std::string op; ASTNodePtr right;
    BinaryOp(ASTNodePtr l, const std::string& o, ASTNodePtr r)
        : left(std::move(l)), op(o), right(std::move(r)) {}
    std::string typeName() const override { return "BinaryOp"; }
};

// ── Statement nodes ────────────────────────────────────────────────────────────
struct Block : ASTNode {
    std::vector<ASTNodePtr> statements;
    std::string typeName() const override { return "Block"; }
};
struct LetDecl : ASTNode {
    std::string name; ASTNodePtr expr;
    LetDecl(const std::string& n, ASTNodePtr e) : name(n), expr(std::move(e)) {}
    std::string typeName() const override { return "LetDecl"; }
};
struct Assignment : ASTNode {
    std::string name; ASTNodePtr expr;
    Assignment(const std::string& n, ASTNodePtr e) : name(n), expr(std::move(e)) {}
    std::string typeName() const override { return "Assignment"; }
};
struct IfStmt : ASTNode {
    ASTNodePtr condition;
    std::unique_ptr<Block> thenBlock;
    std::unique_ptr<Block> elseBlock; // may be nullptr
    IfStmt(ASTNodePtr c, std::unique_ptr<Block> t, std::unique_ptr<Block> e)
        : condition(std::move(c)), thenBlock(std::move(t)), elseBlock(std::move(e)) {}
    std::string typeName() const override { return "IfStmt"; }
};
struct WhileStmt : ASTNode {
    ASTNodePtr condition; std::unique_ptr<Block> body;
    WhileStmt(ASTNodePtr c, std::unique_ptr<Block> b)
        : condition(std::move(c)), body(std::move(b)) {}
    std::string typeName() const override { return "WhileStmt"; }
};
struct PrintStmt : ASTNode {
    ASTNodePtr expr;
    explicit PrintStmt(ASTNodePtr e) : expr(std::move(e)) {}
    std::string typeName() const override { return "PrintStmt"; }
};
struct InputStmt : ASTNode {
    std::string variableName;
    std::string prompt;          // optional prompt string shown before reading
    InputStmt(const std::string& n, const std::string& p = "")
        : variableName(n), prompt(p) {}
    std::string typeName() const override { return "InputStmt"; }
};

// ── Parser ─────────────────────────────────────────────────────────────────────
class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    std::unique_ptr<Block> parse();
    static void printAST(const ASTNode* node, int indent = 0);

private:
    const std::vector<Token>& m_tokens;
    size_t m_pos;

    const Token& peek() const;
    const Token& advance();
    bool check(TokenType t) const;
    bool match(TokenType t);
    const Token& expect(TokenType t, const std::string& msg);
    bool isAtEnd() const;

    std::unique_ptr<Block> parseBlock();
    ASTNodePtr parseStatement();
    ASTNodePtr parseLetDecl();
    ASTNodePtr parseIfStmt();
    ASTNodePtr parseWhileStmt();
    ASTNodePtr parsePrintStmt();
    ASTNodePtr parseInputStmt();
    ASTNodePtr parseExprStatement();
    ASTNodePtr parseExpr();
    ASTNodePtr parseComparison();
    ASTNodePtr parseTerm();
    ASTNodePtr parseFactor();
    ASTNodePtr parsePrimary();
};
