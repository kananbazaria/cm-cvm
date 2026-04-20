#include "VM.h"
#include "Opcode.h"
#include <iostream>

VM::VM(const std::vector<uint8_t>& bytecode, 
       const std::vector<double>& constants,
       const std::vector<std::string>& variableNames)
    : bytecode(bytecode), constants(constants), variableNames(variableNames), ip(0) {}

void VM::push(double value) {
    stack.push_back(value);
}

double VM::pop() {
    double value = stack.back();
    stack.pop_back();
    return value;
}

uint8_t VM::readByte() {
    return bytecode[ip++];
}

void VM::run() {
    while (ip < bytecode.size()) {
        uint8_t instruction = readByte();
        
        switch (static_cast<Opcode>(instruction)) {
            case Opcode::OP_CONSTANT: {
                uint8_t constantIndex = readByte();
                push(constants[constantIndex]);
                break;
            }
            case Opcode::OP_ADD: {
                double b = pop();
                double a = pop();
                push(a + b);
                break;
            }
            case Opcode::OP_SUB: {
                double b = pop();
                double a = pop();
                push(a - b);
                break;
            }
            case Opcode::OP_MUL: {
                double b = pop();
                double a = pop();
                push(a * b);
                break;
            }
            case Opcode::OP_DIV: {
                double b = pop();
                double a = pop();
                push(a / b);
                break;
            }
            case Opcode::OP_EQUAL: {
                double b = pop();
                double a = pop();
                push(a == b ? 1.0 : 0.0); // 1.0 for true, 0.0 for false
                break;
            }
            case Opcode::OP_LESS: {
                double b = pop();
                double a = pop();
                push(a < b ? 1.0 : 0.0);
                break;
            }
            case Opcode::OP_PRINT: {
                std::cout << pop() << std::endl;
                break;
            }
            case Opcode::OP_DEFINE_VAR: {
                uint8_t nameIndex = readByte();
                std::string varName = variableNames[nameIndex];
                globals[varName] = pop();
                break;
            }
            case Opcode::OP_GET_VAR: {
                uint8_t nameIndex = readByte();
                std::string varName = variableNames[nameIndex];
                // In a production VM, you'd add an error check here if variable doesn't exist
                push(globals[varName]);
                break;
            }
            case Opcode::OP_RETURN: {
                return; // Exit the loop when execution is complete
            }
        }
    }
}