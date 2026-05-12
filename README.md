<div align="center">

# ⚡ CVM++

### A Stack-Based Virtual Machine with a Custom Compiler — written in C++17

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square&logo=cplusplus)](https://en.cppreference.com/w/cpp/17)
[![Build](https://img.shields.io/badge/build-passing-brightgreen?style=flat-square)]()
[![License](https://img.shields.io/badge/license-MIT-purple?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=flat-square)]()

> Write `.cvm` scripts. CVM++ lexes, parses, compiles to bytecode, and executes them — all from scratch, no external dependencies.

</div>

---

## 📖 Table of Contents

- [What is CVM++?](#-what-is-cvm)
- [Features](#-features)
- [Project Structure](#-project-structure)
- [Building](#-building)
- [Running Scripts](#-running-scripts)
- [The CVM Language](#-the-cvm-language)
  - [Data Types](#data-types)
  - [Variables](#variables)
  - [Operators](#operators)
  - [Control Flow](#control-flow)
  - [I/O](#io)
- [Examples](#-examples)
- [Debug Mode](#-debug-mode)
- [REPL](#-repl)
- [Architecture](#-architecture)
- [Bytecode Reference](#-bytecode-reference)

---

## 🤔 What is CVM++?

CVM++ is a fully hand-written, from-scratch language implementation in C++17. It includes:

| Component | Description |
|---|---|
| **Lexer** | Tokenizes raw `.cvm` source into a stream of typed tokens |
| **Parser** | Recursive-descent parser that builds a typed AST |
| **Compiler** | AST walker that emits stack-based bytecode |
| **VM** | Fetch-decode-execute loop over bytecode with a value stack and variable map |

There are **zero external dependencies** — just a C++17 compiler and the standard library.

---

## ✨ Features

- ✅ Integer and Boolean data types
- ✅ Variables with `let` declarations
- ✅ Full arithmetic: `+` `-` `*` `/`
- ✅ All comparison operators: `==` `!=` `<` `<=` `>` `>=`
- ✅ `if` / `else` control flow
- ✅ `while` loops
- ✅ `print` for stdout output
- ✅ `input` for stdin reading
- ✅ Single-line comments with `//`
- ✅ `.cvm` script files
- ✅ Interactive **REPL** mode
- ✅ **Debug mode** — prints AST + bytecode disassembly
- ✅ Clean error messages with line numbers
- ✅ Division-by-zero and undefined variable runtime guards

---

## 📁 Project Structure

```
cvm++/
├── src/
│   ├── lexer.h / lexer.cpp       ← Tokenizer
│   ├── parser.h / parser.cpp     ← AST + Recursive-descent parser
│   ├── compiler.h / compiler.cpp ← Bytecode compiler + disassembler
│   ├── vm.h / vm.cpp             ← Stack-based virtual machine
│   └── main.cpp                  ← Entry point (file runner + REPL)
├── tests/
│   ├── test1.cvm                 ← Arithmetic & variables
│   └── test2.cvm                 ← Loops & control flow
├── examples/
│   └── demo.cvm                  ← Demo script
├── CMakeLists.txt
├── Makefile
└── .gitignore
```

---

## 🔧 Building

### Option 1 — Single `g++` command (quickest)

```bash
g++ -std=c++17 -Wall -o cvm src/*.cpp
```

### Option 2 — GNU Make

```bash
make
```

### Option 3 — CMake

```bash
cmake -S . -B build
cmake --build build
# binary will be at build/cvm (or build/cvm.exe on Windows)
```

> **Requirements:** GCC 7+ / Clang 5+ / MSVC 2017+ with C++17 support.

---

## 🚀 Running Scripts

```bash
# Run a .cvm file
./cvm path/to/script.cvm

# Run with debug output (AST + bytecode disassembly)
./cvm path/to/script.cvm --debug

# Start the interactive REPL
./cvm
```

---

## 📝 The CVM Language

### Data Types

| Type | Examples |
|---|---|
| Integer | `0`, `42`, `100`, `-1` (via `0 - 1`) |
| Boolean | `true`, `false` |

### Variables

Declare and assign with `let`. Re-assign by using `let` again with the same name.

```
let x = 10;
let name = 42;
let flag = true;

// Re-assign
let x = x + 1;
```

### Operators

**Arithmetic**

| Operator | Operation |
|---|---|
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division (integer, division-by-zero is a runtime error) |

**Comparison** — all return a Boolean

| Operator | Meaning |
|---|---|
| `==` | Equal |
| `!=` | Not equal |
| `<` | Less than |
| `<=` | Less than or equal |
| `>` | Greater than |
| `>=` | Greater than or equal |

**Operator Precedence** (high → low)

```
*  /          (highest)
+  -
== != < <= > >=  (lowest)
```

### Control Flow

```
// if / else
if (condition) {
    // ...
} else {
    // ...
}

// while loop
while (condition) {
    // ...
}
```

### I/O

```
// Print any expression
print x;
print 42;
print x + y;
print true;

// Read an integer from stdin into a variable
input n;
```

### Comments

```
// This is a single-line comment
let x = 10; // inline comment
```

---

## 💡 Examples

### Arithmetic

```
let a = 5;
let b = 3;
let c = a * b + 2;
print c;           // → 17
```

### While Loop

```
let x = 0;
while (x < 5) {
    print x;
    let x = x + 1;
}
// Output: 0 1 2 3 4
```

### If / Else

```
let score = 85;
if (score >= 90) {
    print 1;    // grade A
} else {
    print 0;    // not A
}
// Output: 0
```

### Countdown

```
let x = 100;
let a = 95;
while (x > a) {
    print x;
    let x = x - 1;
}
// Output: 100 99 98 97 96
```

### User Input

```
input n;
let result = n * n;
print result;
```

---

## 🔍 Debug Mode

Pass `--debug` to print the AST and bytecode disassembly before executing:

```bash
./cvm tests/test1.cvm --debug
```

```
=== AST ===
Block
  LetDecl(a)
    NumberLiteral(5)
  LetDecl(b)
    NumberLiteral(3)
  LetDecl(c)
    BinaryOp(+)
      BinaryOp(*)
        Identifier(a)
        Identifier(b)
      NumberLiteral(2)
  PrintStmt
    Identifier(c)

=== Bytecode ===
0000  OP_PUSH_INT  5
0001  OP_STORE  "a"
0002  OP_PUSH_INT  3
0003  OP_STORE  "b"
0004  OP_LOAD  "a"
0005  OP_LOAD  "b"
0006  OP_MUL
0007  OP_PUSH_INT  2
0008  OP_ADD
0009  OP_STORE  "c"
0010  OP_LOAD  "c"
0011  OP_PRINT
0012  OP_HALT

17
```

---

## 💻 REPL

Run `./cvm` with no arguments to start the interactive REPL:

```
CVM++ REPL — type 'exit' to quit
cvm> let x = 10;
cvm> let y = 20;
cvm> print x + y;
30
cvm> exit
```

> Variables persist across REPL lines within the same session.

---

## 🏗 Architecture

```
Source (.cvm)
     │
     ▼
 ┌────────┐     std::vector<Token>
 │ Lexer  │ ──────────────────────▶ ┌────────┐
 └────────┘                         │ Parser │
                                    └────────┘
                                         │ std::unique_ptr<Block> (AST)
                                         ▼
                                   ┌──────────┐
                                   │ Compiler │
                                   └──────────┘
                                         │ std::vector<Instruction> (Bytecode)
                                         ▼
                                      ┌────┐
                                      │ VM │ ──▶ stdout
                                      └────┘
```

The VM maintains:
- **Value stack** — `std::vector<Value>` where `Value` is either an `int32_t` or `bool`
- **Variable map** — `std::unordered_map<std::string, Value>`
- **Instruction pointer** — integer index into the bytecode vector

---

## 📋 Bytecode Reference

| Opcode | Operands | Description |
|---|---|---|
| `OP_PUSH_INT` | `int32` | Push integer literal onto stack |
| `OP_PUSH_BOOL` | `bool` | Push boolean literal onto stack |
| `OP_ADD` | — | Pop two ints, push their sum |
| `OP_SUB` | — | Pop two ints, push difference |
| `OP_MUL` | — | Pop two ints, push product |
| `OP_DIV` | — | Pop two ints, push quotient (errors on div/0) |
| `OP_EQ` | — | Pop two values, push `true` if equal |
| `OP_NOT_EQ` | — | Pop two values, push `true` if not equal |
| `OP_LESS` | — | Pop two ints, push `true` if left < right |
| `OP_LESS_EQ` | — | Pop two ints, push `true` if left <= right |
| `OP_GREATER` | — | Pop two ints, push `true` if left > right |
| `OP_GREATER_EQ` | — | Pop two ints, push `true` if left >= right |
| `OP_STORE` | `name` | Pop top of stack, store in named variable |
| `OP_LOAD` | `name` | Push value of named variable onto stack |
| `OP_JUMP_IF_FALSE` | `target` | Pop condition; jump to target index if falsy |
| `OP_JUMP` | `target` | Unconditional jump to target index |
| `OP_PRINT` | — | Pop top of stack, print to stdout |
| `OP_INPUT` | `name` | Read integer from stdin, push and store |
| `OP_HALT` | — | Stop execution |

---

## 📄 License

MIT — free to use, modify, and distribute.

---

<div align="center">

**Built from scratch in C++17 — no libraries, no shortcuts.**

*Lexer → Parser → Compiler → VM — all by hand.*

</div>
