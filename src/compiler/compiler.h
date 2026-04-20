#pragma once
#include <vector>
#include <cstdint>
#include <string>
#include <memory>
#include "../parser/AST.h"

class Compiler {
public:
    Compiler();
    
    // Takes the AST and returns a flat array of raw bytes (Bytecode)
    std::vector<uint8_t> compile(const std::vector<std::unique_ptr<Stmt>>& statements);
    
    // Storage for actual values (since bytecode is just instruction numbers)
    std::vector<double> constants; 
    std::vector<std::string> variableNames;

private:
    std::vector<uint8_t> bytecode;

    void emitByte(uint8_t byte);
    void compileStatement(Stmt* stmt);
    void compileExpression(Expr* expr);
    
    uint8_t addConstant(double value);
    uint8_t addVariableName(const std::string& name);
};