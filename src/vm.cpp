#include "vm.h"
#include <iostream>
#include <limits>
#include <cstdlib>

void VM::push(Value v) { m_stack.push_back(v); }

Value VM::pop() {
    if (m_stack.empty()) {
        std::cerr << "Runtime error: stack underflow\n";
        std::exit(1);
    }
    Value v = m_stack.back();
    m_stack.pop_back();
    return v;
}

Value& VM::top() {
    if (m_stack.empty()) {
        std::cerr << "Runtime error: stack underflow\n";
        std::exit(1);
    }
    return m_stack.back();
}

void VM::execute(const Bytecode& code) {
    m_stack.clear();
    size_t ip = 0; // instruction pointer

    while (ip < code.size()) {
        const Instruction& ins = code[ip];
        ++ip;

        switch (ins.op) {
            case OpCode::OP_PUSH_INT:
                push(Value::fromInt(ins.intArg));
                break;

            case OpCode::OP_PUSH_BOOL:
                push(Value::fromBool(ins.boolArg));
                break;

            case OpCode::OP_PUSH_STRING:
                push(Value::fromString(ins.strArg));
                break;

            case OpCode::OP_NEG: {
                Value a = pop();
                push(Value::fromInt(-a.intVal));
                break;
            }

            case OpCode::OP_ADD: {
                Value b = pop(), a = pop();
                push(Value::fromInt(a.intVal + b.intVal));
                break;
            }
            case OpCode::OP_SUB: {
                Value b = pop(), a = pop();
                push(Value::fromInt(a.intVal - b.intVal));
                break;
            }
            case OpCode::OP_MUL: {
                Value b = pop(), a = pop();
                push(Value::fromInt(a.intVal * b.intVal));
                break;
            }
            case OpCode::OP_DIV: {
                Value b = pop(), a = pop();
                if (b.intVal == 0) {
                    std::cerr << "Runtime error: division by zero\n";
                    std::exit(1);
                }
                push(Value::fromInt(a.intVal / b.intVal));
                break;
            }
            case OpCode::OP_EQ: {
                Value b = pop(), a = pop();
                bool result;
                if (a.kind == Value::Kind::INT && b.kind == Value::Kind::INT)
                    result = (a.intVal == b.intVal);
                else if (a.kind == Value::Kind::BOOL && b.kind == Value::Kind::BOOL)
                    result = (a.boolVal == b.boolVal);
                else result = false;
                push(Value::fromBool(result));
                break;
            }
            case OpCode::OP_NOT_EQ: {
                Value b = pop(), a = pop();
                bool result;
                if (a.kind == Value::Kind::INT && b.kind == Value::Kind::INT)
                    result = (a.intVal != b.intVal);
                else if (a.kind == Value::Kind::BOOL && b.kind == Value::Kind::BOOL)
                    result = (a.boolVal != b.boolVal);
                else result = true;
                push(Value::fromBool(result));
                break;
            }
            case OpCode::OP_LESS: {
                Value b = pop(), a = pop();
                push(Value::fromBool(a.intVal < b.intVal));
                break;
            }
            case OpCode::OP_LESS_EQ: {
                Value b = pop(), a = pop();
                push(Value::fromBool(a.intVal <= b.intVal));
                break;
            }
            case OpCode::OP_GREATER: {
                Value b = pop(), a = pop();
                push(Value::fromBool(a.intVal > b.intVal));
                break;
            }
            case OpCode::OP_GREATER_EQ: {
                Value b = pop(), a = pop();
                push(Value::fromBool(a.intVal >= b.intVal));
                break;
            }
            case OpCode::OP_STORE: {
                Value v = pop();
                vars[ins.strArg] = v;
                break;
            }
            case OpCode::OP_LOAD: {
                auto it = vars.find(ins.strArg);
                if (it == vars.end()) {
                    std::cerr << "Runtime error: undefined variable '" << ins.strArg << "'\n";
                    std::exit(1);
                }
                push(it->second);
                break;
            }
            case OpCode::OP_JUMP_IF_FALSE: {
                Value cond = pop();
                if (!cond.isTruthy()) ip = (size_t)ins.intArg;
                break;
            }
            case OpCode::OP_JUMP:
                ip = (size_t)ins.intArg;
                break;

            case OpCode::OP_PRINT: {
                Value v = pop();
                if (v.kind == Value::Kind::INT)    std::cout << v.intVal  << "\n";
                else if (v.kind == Value::Kind::BOOL) std::cout << (v.boolVal ? "true" : "false") << "\n";
                else                               std::cout << v.strVal  << "\n";
                break;
            }
            case OpCode::OP_INPUT: {
                // Print prompt if provided
                if (!ins.strArg2.empty())
                    std::cout << ins.strArg2 << std::flush;
                int32_t n = 0;
                while (!(std::cin >> n)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cerr << "Invalid input. Please enter an integer: ";
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                Value v = Value::fromInt(n);
                push(v);
                vars[ins.strArg] = v;
                break;
            }
            case OpCode::OP_HALT:
                return;

            default:
                std::cerr << "Runtime error: unknown opcode\n";
                std::exit(1);
        }
    }
}
