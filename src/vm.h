#pragma once
#include "compiler.h"
#include <unordered_map>
#include <vector>
#include <string>

// ── Runtime Value ──────────────────────────────────────────────────────────────
struct Value {
    enum class Kind { INT, BOOL } kind = Kind::INT;
    int32_t intVal  = 0;
    bool    boolVal = false;

    static Value fromInt(int32_t v)  { Value val; val.kind = Kind::INT;  val.intVal  = v; return val; }
    static Value fromBool(bool v)    { Value val; val.kind = Kind::BOOL; val.boolVal = v; return val; }

    // Truthy: INT != 0, BOOL == true
    bool isTruthy() const { return kind == Kind::INT ? (intVal != 0) : boolVal; }
};

// ── Virtual Machine ────────────────────────────────────────────────────────────
class VM {
public:
    std::unordered_map<std::string, Value> vars; // persistent across REPL calls

    void execute(const Bytecode& code);

private:
    std::vector<Value> m_stack;

    void        push(Value v);
    Value       pop();
    Value&      top();
};
