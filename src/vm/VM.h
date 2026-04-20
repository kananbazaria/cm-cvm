#pragma once
#include <vector>
#include <cstdint>
#include <string>
#include <unordered_map>

class VM {
public:
    // The VM needs the bytecode, plus the constants and variable names from the compiler
    VM(const std::vector<uint8_t>& bytecode, 
       const std::vector<double>& constants,
       const std::vector<std::string>& variableNames);
       
    void run();

private:
    std::vector<uint8_t> bytecode;
    std::vector<double> constants;
    std::vector<std::string> variableNames;
    
    std::vector<double> stack; // The core data structure of our VM
    std::unordered_map<std::string, double> globals; // To store variables like 'let x = 10'
    
    size_t ip; // Instruction Pointer (keeps track of where we are in bytecode)

    void push(double value);
    double pop();
    uint8_t readByte();
};