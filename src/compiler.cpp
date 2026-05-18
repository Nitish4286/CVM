#include "compiler.h"
#include <iomanip>
#include <iostream>

size_t Compiler::emit(Instruction instr) {
    m_code.push_back(std::move(instr));
    return m_code.size() - 1;
}

void Compiler::patch(size_t idx, int32_t target) {
    m_code[idx].intArg = target;
}

Bytecode Compiler::compile(const Block* program) {
    m_code.clear();
    compileBlock(program);
    emit({OpCode::OP_HALT});
    return m_code;
}

void Compiler::compileBlock(const Block* block) {
    for (const auto& stmt : block->statements)
        compileNode(stmt.get());
}

void Compiler::compileNode(const ASTNode* node) {
    // ── LetDecl ────────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const LetDecl*>(node)) {
        compileExpr(n->expr.get());
        emit({OpCode::OP_STORE, 0, false, n->name});
        return;
    }
    // ── Assignment ─────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const Assignment*>(node)) {
        compileExpr(n->expr.get());
        emit({OpCode::OP_STORE, 0, false, n->name});
        return;
    }
    // ── PrintStmt ──────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const PrintStmt*>(node)) {
        compileExpr(n->expr.get());
        emit({OpCode::OP_PRINT});
        return;
    }
    // ── InputStmt ─────────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const InputStmt*>(node)) {
        Instruction ins{OpCode::OP_INPUT};
        ins.strArg  = n->variableName;
        ins.strArg2 = n->prompt;       // may be empty
        emit(ins);
        return;
    }
    // ── IfStmt ─────────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const IfStmt*>(node)) {
        compileExpr(n->condition.get());
        size_t jumpFalse = emit({OpCode::OP_JUMP_IF_FALSE, 0});
        compileBlock(n->thenBlock.get());
        if (n->elseBlock) {
            size_t jumpEnd = emit({OpCode::OP_JUMP, 0});
            patch(jumpFalse, (int32_t)m_code.size());
            compileBlock(n->elseBlock.get());
            patch(jumpEnd, (int32_t)m_code.size());
        } else {
            patch(jumpFalse, (int32_t)m_code.size());
        }
        return;
    }
    // ── WhileStmt ──────────────────────────────────────────────────────────────
    if (auto* n = dynamic_cast<const WhileStmt*>(node)) {
        int32_t loopStart = (int32_t)m_code.size();
        compileExpr(n->condition.get());
        size_t jumpFalse = emit({OpCode::OP_JUMP_IF_FALSE, 0});
        compileBlock(n->body.get());
        emit({OpCode::OP_JUMP, loopStart});
        patch(jumpFalse, (int32_t)m_code.size());
        return;
    }
    // Fallthrough: treat as expression
    compileExpr(node);
}

void Compiler::compileExpr(const ASTNode* node) {
    if (auto* n = dynamic_cast<const NumberLiteral*>(node)) {
        emit({OpCode::OP_PUSH_INT, n->value});
        return;
    }
    if (auto* n = dynamic_cast<const StringLiteral*>(node)) {
        Instruction ins{OpCode::OP_PUSH_STRING};
        ins.strArg = n->value;
        emit(ins);
        return;
    }
    if (auto* n = dynamic_cast<const BoolLiteral*>(node)) {
        emit({OpCode::OP_PUSH_BOOL, 0, n->value});
        return;
    }
    if (auto* n = dynamic_cast<const UnaryMinus*>(node)) {
        compileExpr(n->operand.get());
        emit({OpCode::OP_NEG});
        return;
    }
    if (auto* n = dynamic_cast<const Identifier*>(node)) {
        emit({OpCode::OP_LOAD, 0, false, n->name});
        return;
    }
    if (auto* n = dynamic_cast<const BinaryOp*>(node)) {
        compileExpr(n->left.get());
        compileExpr(n->right.get());
        if      (n->op == "+")  emit({OpCode::OP_ADD});
        else if (n->op == "-")  emit({OpCode::OP_SUB});
        else if (n->op == "*")  emit({OpCode::OP_MUL});
        else if (n->op == "/")  emit({OpCode::OP_DIV});
        else if (n->op == "==") emit({OpCode::OP_EQ});
        else if (n->op == "!=") emit({OpCode::OP_NOT_EQ});
        else if (n->op == "<")  emit({OpCode::OP_LESS});
        else if (n->op == "<=") emit({OpCode::OP_LESS_EQ});
        else if (n->op == ">")  emit({OpCode::OP_GREATER});
        else if (n->op == ">=") emit({OpCode::OP_GREATER_EQ});
        return;
    }
    std::cerr << "Compiler error: Unknown expression node '" << node->typeName() << "'\n";
    std::exit(1);
}

void Compiler::disassemble(const Bytecode& code) {
    for (size_t i = 0; i < code.size(); ++i) {
        const auto& ins = code[i];
        std::cout << std::setw(4) << std::setfill('0') << i << "  " << opName(ins.op);
        switch (ins.op) {
            case OpCode::OP_PUSH_INT:      std::cout << "  " << ins.intArg;  break;
            case OpCode::OP_PUSH_BOOL:     std::cout << "  " << (ins.boolArg ? "true" : "false"); break;
            case OpCode::OP_STORE:
            case OpCode::OP_LOAD:
            case OpCode::OP_INPUT:         std::cout << "  \"" << ins.strArg << "\""; break;
            case OpCode::OP_JUMP_IF_FALSE:
            case OpCode::OP_JUMP:          std::cout << "  -> " << ins.intArg; break;
            default: break;
        }
        std::cout << "\n";
    }
}
