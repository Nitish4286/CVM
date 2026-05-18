#pragma once
#include "compiler.h"
#include <unordered_map>
#include <vector>
#include <string>

// ── Runtime Value ──────────────────────────────────────────────────────────────
struct Value {
    enum class Kind { INT, BOOL, STRING } kind = Kind::INT;
    int32_t     intVal  = 0;
    bool        boolVal = false;
    std::string strVal  = {};

    static Value fromInt(int32_t v)    { Value val; val.kind = Kind::INT;    val.intVal  = v; return val; }
    static Value fromBool(bool v)      { Value val; val.kind = Kind::BOOL;   val.boolVal = v; return val; }
    static Value fromString(const std::string& v) { Value val; val.kind = Kind::STRING; val.strVal = v; return val; }

    // Truthy: INT != 0, BOOL == true, STRING non-empty
    bool isTruthy() const {
        if (kind == Kind::INT)    return intVal != 0;
        if (kind == Kind::BOOL)   return boolVal;
        return !strVal.empty();
    }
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
