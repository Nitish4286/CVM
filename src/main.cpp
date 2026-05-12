#include "lexer.h"
#include "parser.h"
#include "compiler.h"
#include "vm.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

// ── Helpers ───────────────────────────────────────────────────────────────────
static std::string readFile(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "Error: Cannot open file '" << path << "'\n";
        std::exit(1);
    }
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

static void runSource(const std::string& source, bool debug, VM& vm) {
    // Lex
    Lexer lexer(source);
    auto tokens = lexer.tokenize();

    // Parse
    Parser parser(tokens);
    auto ast = parser.parse();

    if (debug) {
        std::cout << "=== AST ===\n";
        Parser::printAST(ast.get());
        std::cout << "\n";
    }

    // Compile
    Compiler compiler;
    auto bytecode = compiler.compile(ast.get());

    if (debug) {
        std::cout << "=== Bytecode ===\n";
        Compiler::disassemble(bytecode);
        std::cout << "\n";
    }

    // Execute
    vm.execute(bytecode);
}

// ── REPL ───────────────────────────────────────────────────────────────────────
static void runREPL() {
    VM vm;
    std::string line;
    std::cout << "CVM++ REPL — type 'exit' to quit\n";
    while (true) {
        std::cout << "cvm> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;
        if (line.empty()) continue;
        runSource(line, false, vm);
    }
}

// ── Entry point ────────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    if (argc == 1) {
        runREPL();
        return 0;
    }

    bool debug = false;
    std::string filepath;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--debug") debug = true;
        else filepath = arg;
    }

    if (filepath.empty()) {
        std::cerr << "Usage: cvm [script.cvm] [--debug]\n";
        return 1;
    }

    std::string source = readFile(filepath);
    VM vm;
    runSource(source, debug, vm);
    return 0;
}
