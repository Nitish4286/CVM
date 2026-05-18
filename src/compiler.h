#pragma once
#include "parser.h"
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>

// ── Opcodes ────────────────────────────────────────────────────────────────────
enum class OpCode : uint8_t {
    OP_PUSH_INT,       // push integer literal
    OP_PUSH_BOOL,      // push boolean literal
    OP_PUSH_STRING,    // push string literal (strArg)
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_NEG,            // unary negation
    OP_EQ,
    OP_NOT_EQ,
    OP_LESS,
    OP_LESS_EQ,
    OP_GREATER,
    OP_GREATER_EQ,
    OP_STORE,          // pop and store to named variable
    OP_LOAD,           // load named variable onto stack
    OP_JUMP_IF_FALSE,  // pop condition; if false jump to intArg
    OP_JUMP,           // unconditional jump to intArg
    OP_PRINT,          // pop and print
    OP_INPUT,          // show prompt (strArg=prompt), read int from stdin → store in intArg name
    OP_HALT
};

inline std::string opName(OpCode op) {
    switch (op) {
        case OpCode::OP_PUSH_INT:      return "OP_PUSH_INT";
        case OpCode::OP_PUSH_BOOL:     return "OP_PUSH_BOOL";
        case OpCode::OP_PUSH_STRING:   return "OP_PUSH_STRING";
        case OpCode::OP_ADD:           return "OP_ADD";
        case OpCode::OP_SUB:           return "OP_SUB";
        case OpCode::OP_MUL:           return "OP_MUL";
        case OpCode::OP_DIV:           return "OP_DIV";
        case OpCode::OP_NEG:           return "OP_NEG";
        case OpCode::OP_EQ:            return "OP_EQ";
        case OpCode::OP_NOT_EQ:        return "OP_NOT_EQ";
        case OpCode::OP_LESS:          return "OP_LESS";
        case OpCode::OP_LESS_EQ:       return "OP_LESS_EQ";
        case OpCode::OP_GREATER:       return "OP_GREATER";
        case OpCode::OP_GREATER_EQ:    return "OP_GREATER_EQ";
        case OpCode::OP_STORE:         return "OP_STORE";
        case OpCode::OP_LOAD:          return "OP_LOAD";
        case OpCode::OP_JUMP_IF_FALSE: return "OP_JUMP_IF_FALSE";
        case OpCode::OP_JUMP:          return "OP_JUMP";
        case OpCode::OP_PRINT:         return "OP_PRINT";
        case OpCode::OP_INPUT:         return "OP_INPUT";
        case OpCode::OP_HALT:          return "OP_HALT";
        default:                       return "OP_???";
    }
}

// ── Instruction ────────────────────────────────────────────────────────────────
struct Instruction {
    OpCode      op;
    int32_t     intArg  = 0;     // OP_PUSH_INT, OP_JUMP, OP_JUMP_IF_FALSE
    bool        boolArg = false; // OP_PUSH_BOOL
    std::string strArg  = {};    // OP_STORE, OP_LOAD, OP_INPUT (varname), OP_PUSH_STRING
    std::string strArg2 = {};    // OP_INPUT: prompt text
};

using Bytecode = std::vector<Instruction>;

// ── Compiler ───────────────────────────────────────────────────────────────────
class Compiler {
public:
    Bytecode compile(const Block* program);
    static void disassemble(const Bytecode& code);

private:
    Bytecode m_code;

    size_t emit(Instruction instr);
    void patch(size_t idx, int32_t target);
    void compileBlock(const Block* block);
    void compileNode(const ASTNode* node);
    void compileExpr(const ASTNode* node);
};
