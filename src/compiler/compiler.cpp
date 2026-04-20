#include "compiler.h"
#include "../vm/Opcode.h"
#include <stdexcept>

Compiler::Compiler() {}

std::vector<uint8_t> Compiler::compile(const std::vector<std::unique_ptr<Stmt>>& statements) {
    for (const auto& stmt : statements) {
        compileStatement(stmt.get());
    }
    emitByte(static_cast<uint8_t>(Opcode::OP_RETURN));
    return bytecode;
}

void Compiler::emitByte(uint8_t byte) {
    bytecode.push_back(byte);
}

uint8_t Compiler::addConstant(double value) {
    constants.push_back(value);
    return constants.size() - 1; // Return the index
}

uint8_t Compiler::addVariableName(const std::string& name) {
    variableNames.push_back(name);
    return variableNames.size() - 1; // Return the index
}

void Compiler::compileStatement(Stmt* stmt) {
    if (auto printStmt = dynamic_cast<PrintStmt*>(stmt)) {
        compileExpression(printStmt->expression.get());
        emitByte(static_cast<uint8_t>(Opcode::OP_PRINT));
    } 
    else if (auto letStmt = dynamic_cast<LetStmt*>(stmt)) {
        if (letStmt->initializer) {
            compileExpression(letStmt->initializer.get());
        } else {
            // Default to 0 if no initializer (e.g., "let x;")
            uint8_t constIndex = addConstant(0.0);
            emitByte(static_cast<uint8_t>(Opcode::OP_CONSTANT));
            emitByte(constIndex);
        }
        uint8_t nameIndex = addVariableName(letStmt->name.lexeme);
        emitByte(static_cast<uint8_t>(Opcode::OP_DEFINE_VAR));
        emitByte(nameIndex);
    }
}

void Compiler::compileExpression(Expr* expr) {
    if (auto literal = dynamic_cast<LiteralExpr*>(expr)) {
        if (literal->value.type == TokenType::NUMBER) {
            double val = std::stod(literal->value.lexeme);
            uint8_t index = addConstant(val);
            emitByte(static_cast<uint8_t>(Opcode::OP_CONSTANT));
            emitByte(index);
        }
    } 
    else if (auto varExpr = dynamic_cast<VariableExpr*>(expr)) {
        uint8_t nameIndex = addVariableName(varExpr->name.lexeme);
        emitByte(static_cast<uint8_t>(Opcode::OP_GET_VAR));
        emitByte(nameIndex);
    }
    else if (auto binary = dynamic_cast<BinaryExpr*>(expr)) {
        // Compile left side first, then right side (Stack rules!)
        compileExpression(binary->left.get());
        compileExpression(binary->right.get());

        switch (binary->op.type) {
            case TokenType::PLUS:  emitByte(static_cast<uint8_t>(Opcode::OP_ADD)); break;
            case TokenType::MINUS: emitByte(static_cast<uint8_t>(Opcode::OP_SUB)); break;
            case TokenType::STAR:  emitByte(static_cast<uint8_t>(Opcode::OP_MUL)); break;
            case TokenType::SLASH: emitByte(static_cast<uint8_t>(Opcode::OP_DIV)); break;
            case TokenType::EQUAL_EQUAL: emitByte(static_cast<uint8_t>(Opcode::OP_EQUAL)); break;
            case TokenType::LESS:  emitByte(static_cast<uint8_t>(Opcode::OP_LESS)); break;
            default: throw std::runtime_error("Unknown binary operator in compiler.");
        }
    }
}