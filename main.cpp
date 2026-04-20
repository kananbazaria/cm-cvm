#include <iostream>
#include <string>
#include "src/lexer/lexer.h"
#include "src/parser/parser.h"
#include "src/compiler/compiler.h"
#include "src/vm/VM.h"

int main() {
    // 1. Write some custom CVM++ code!
 std::string sourceCode = 
    "let base = 20;\n"
    "let height = 50;\n"
    "let area = base * height;\n"
    "let is_large = 500 < area;\n" // Returns 1 if true, 0 if false
    "print(area);\n"
    "print(is_large);\n";


    std::cout << "--- CVM++ Executing ---\n";

    try {
        // Step 1: Lexical Analysis
        Lexer lexer(sourceCode);
        auto tokens = lexer.scanTokens();

        // Step 2: Parsing (Build AST)
        Parser parser(tokens);
        auto ast = parser.parse();
        // Step 3: Compilation (AST to Bytecode)
        Compiler compiler;
        auto bytecode = compiler.compile(ast);

        // --- RAW BYTECODE PRINTING ---
        std::cout << "Raw Bytecode: ";
        for (int byte : bytecode) {
            std::cout << (int)byte << " "; 
        }
        std::cout << "\n-----------------------\n";

        // Step 4: Execution (Virtual Machine)
        VM vm(bytecode, compiler.constants, compiler.variableNames);
        vm.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    std::cout << "-----------------------\n";
    return 0;
}