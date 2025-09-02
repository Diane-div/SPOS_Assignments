#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <string>
#include <unordered_map>
#include <vector>

struct Opcode {
    std::string mnemonic;
    int code;
    int format;  // 1, 2, 3, or 4 (if you want)
};

struct IntermediateLine {
    int lineNo;
    std::string label;
    std::string opcode;
    std::string operand;
    int loc;
};

#endif
