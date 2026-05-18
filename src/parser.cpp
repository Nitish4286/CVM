#include "parser.h"
#include <iostream>
#include <cstdlib>

Parser::Parser(const std::vector<Token>& tokens) : m_tokens(tokens), m_pos(0) {}

const Token& Parser::peek() const { return m_tokens[m_pos]; }
bool Parser::isAtEnd() const { return peek().type == TokenType::END_OF_FILE; }

const Token& Parser::advance() {
    if (!isAtEnd()) ++m_pos;
    return m_tokens[m_pos - 1];
}
bool Parser::check(TokenType t) const { return peek().type == t; }
bool Parser::match(TokenType t) { if (check(t)) { advance(); return true; } return false; }

const Token& Parser::expect(TokenType t, const std::string& msg) {
    if (!check(t)) {
        std::cerr << "Parse error at line " << peek().line << ": " << msg
                  << " (got '" << peek().value << "')\n";
        std::exit(1);
    }
    return advance();
}

std::unique_ptr<Block> Parser::parse() {
    auto block = std::make_unique<Block>();
    while (!isAtEnd()) block->statements.push_back(parseStatement());
    return block;
}

std::unique_ptr<Block> Parser::parseBlock() {
    expect(TokenType::LBRACE, "Expected '{'");
    auto block = std::make_unique<Block>();
    while (!check(TokenType::RBRACE) && !isAtEnd())
        block->statements.push_back(parseStatement());
    expect(TokenType::RBRACE, "Expected '}'");
    return block;
}

ASTNodePtr Parser::parseStatement() {
    if (check(TokenType::LET))   return parseLetDecl();
    if (check(TokenType::IF))    return parseIfStmt();
    if (check(TokenType::WHILE)) return parseWhileStmt();
    if (check(TokenType::PRINT)) return parsePrintStmt();
    if (check(TokenType::INPUT)) return parseInputStmt();
    return parseExprStatement();
}

ASTNodePtr Parser::parseLetDecl() {
    advance(); // 'let'
    const Token& name = expect(TokenType::IDENTIFIER, "Expected variable name after 'let'");
    expect(TokenType::EQUALS, "Expected '=' after variable name");
    auto expr = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after let declaration");
    return std::make_unique<LetDecl>(name.value, std::move(expr));
}

ASTNodePtr Parser::parseIfStmt() {
    advance(); // 'if'
    expect(TokenType::LPAREN, "Expected '(' after 'if'");
    auto cond = parseExpr();
    expect(TokenType::RPAREN, "Expected ')' after condition");
    auto thenB = parseBlock();
    std::unique_ptr<Block> elseB;
    if (match(TokenType::ELSE)) elseB = parseBlock();
    return std::make_unique<IfStmt>(std::move(cond), std::move(thenB), std::move(elseB));
}

ASTNodePtr Parser::parseWhileStmt() {
    advance(); // 'while'
    expect(TokenType::LPAREN, "Expected '(' after 'while'");
    auto cond = parseExpr();
    expect(TokenType::RPAREN, "Expected ')' after condition");
    auto body = parseBlock();
    return std::make_unique<WhileStmt>(std::move(cond), std::move(body));
}

ASTNodePtr Parser::parsePrintStmt() {
    advance(); // 'print'
    auto expr = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after print");
    return std::make_unique<PrintStmt>(std::move(expr));
}

ASTNodePtr Parser::parseInputStmt() {
    advance(); // 'input'
    // Optional string prompt: input "Enter x:" a;
    std::string prompt;
    if (check(TokenType::STRING)) {
        prompt = advance().value;
    }
    const Token& name = expect(TokenType::IDENTIFIER, "Expected variable name after 'input'");
    expect(TokenType::SEMICOLON, "Expected ';' after input");
    return std::make_unique<InputStmt>(name.value, prompt);
}

ASTNodePtr Parser::parseExprStatement() {
    auto expr = parseExpr();
    expect(TokenType::SEMICOLON, "Expected ';' after expression");
    return expr;
}

ASTNodePtr Parser::parseExpr()       { return parseComparison(); }

ASTNodePtr Parser::parseComparison() {
    auto left = parseTerm();
    while (check(TokenType::EQ_EQ)      || check(TokenType::NOT_EQ) ||
           check(TokenType::LESS)       || check(TokenType::LESS_EQ) ||
           check(TokenType::GREATER)    || check(TokenType::GREATER_EQ)) {
        std::string op = advance().value;
        left = std::make_unique<BinaryOp>(std::move(left), op, parseTerm());
    }
    return left;
}

ASTNodePtr Parser::parseTerm() {
    auto left = parseFactor();
    while (check(TokenType::PLUS) || check(TokenType::MINUS)) {
        std::string op = advance().value;
        left = std::make_unique<BinaryOp>(std::move(left), op, parseFactor());
    }
    return left;
}

ASTNodePtr Parser::parseFactor() {
    auto left = parsePrimary();
    while (check(TokenType::STAR) || check(TokenType::SLASH)) {
        std::string op = advance().value;
        left = std::make_unique<BinaryOp>(std::move(left), op, parsePrimary());
    }
    return left;
}

ASTNodePtr Parser::parsePrimary() {
    if (check(TokenType::NUMBER))     { auto v = std::stoi(advance().value); return std::make_unique<NumberLiteral>(v); }
    if (check(TokenType::STRING))     { std::string s = advance().value; return std::make_unique<StringLiteral>(s); }
    if (check(TokenType::BOOL_TRUE))  { advance(); return std::make_unique<BoolLiteral>(true); }
    if (check(TokenType::BOOL_FALSE)) { advance(); return std::make_unique<BoolLiteral>(false); }
    if (check(TokenType::IDENTIFIER)) { std::string n = advance().value; return std::make_unique<Identifier>(n); }
    // Unary minus: -expr
    if (check(TokenType::MINUS)) {
        advance();
        auto operand = parsePrimary();
        return std::make_unique<UnaryMinus>(std::move(operand));
    }
    if (match(TokenType::LPAREN)) {
        auto expr = parseExpr();
        expect(TokenType::RPAREN, "Expected ')'");
        return expr;
    }
    std::cerr << "Parse error at line " << peek().line << ": Unexpected token '" << peek().value << "'\n";
    std::exit(1);
}

void Parser::printAST(const ASTNode* node, int indent) {
    std::string p(indent * 2, ' ');
    if (!node) { std::cout << p << "(null)\n"; return; }
    if (auto* n = dynamic_cast<const NumberLiteral*>(node))
        std::cout << p << "NumberLiteral(" << n->value << ")\n";
    else if (auto* n = dynamic_cast<const BoolLiteral*>(node))
        std::cout << p << "BoolLiteral(" << (n->value ? "true" : "false") << ")\n";
    else if (auto* n = dynamic_cast<const Identifier*>(node))
        std::cout << p << "Identifier(" << n->name << ")\n";
    else if (auto* n = dynamic_cast<const BinaryOp*>(node)) {
        std::cout << p << "BinaryOp(" << n->op << ")\n";
        printAST(n->left.get(), indent+1); printAST(n->right.get(), indent+1);
    } else if (auto* n = dynamic_cast<const LetDecl*>(node)) {
        std::cout << p << "LetDecl(" << n->name << ")\n";
        printAST(n->expr.get(), indent+1);
    } else if (auto* n = dynamic_cast<const Assignment*>(node)) {
        std::cout << p << "Assignment(" << n->name << ")\n";
        printAST(n->expr.get(), indent+1);
    } else if (auto* n = dynamic_cast<const PrintStmt*>(node)) {
        std::cout << p << "PrintStmt\n";
        printAST(n->expr.get(), indent+1);
    } else if (auto* n = dynamic_cast<const InputStmt*>(node))
        std::cout << p << "InputStmt(" << n->variableName << ")\n";
    else if (auto* n = dynamic_cast<const IfStmt*>(node)) {
        std::cout << p << "IfStmt\n" << p << "  condition:\n";
        printAST(n->condition.get(), indent+2);
        std::cout << p << "  then:\n"; printAST(n->thenBlock.get(), indent+2);
        if (n->elseBlock) { std::cout << p << "  else:\n"; printAST(n->elseBlock.get(), indent+2); }
    } else if (auto* n = dynamic_cast<const WhileStmt*>(node)) {
        std::cout << p << "WhileStmt\n" << p << "  condition:\n";
        printAST(n->condition.get(), indent+2);
        std::cout << p << "  body:\n"; printAST(n->body.get(), indent+2);
    } else if (auto* n = dynamic_cast<const Block*>(node)) {
        std::cout << p << "Block\n";
        for (const auto& s : n->statements) printAST(s.get(), indent+1);
    }
}
