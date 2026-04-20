#pragma once
#include <cstdint>

// uint8_t is perfect for bytecode (1 byte per instruction)
enum class Opcode : uint8_t {
    OP_CONSTANT,      // Load a number
    OP_ADD,           // Addition
    OP_SUB,           // Subtraction
    OP_MUL,           // Multiplication
    OP_DIV,           // Division
    OP_EQUAL,         // ==
    OP_LESS,          // <
    OP_PRINT,         // Print to console
    OP_DEFINE_VAR,    // Create a new variable
    OP_GET_VAR,       // Retrieve a variable's value
    OP_RETURN         // End of execution
};