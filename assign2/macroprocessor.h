#ifndef MACROPROCESSOR_H
#define MACROPROCESSOR_H

#include <string>
#include <vector>
#include <unordered_map>

struct MDTEntry {
    int index;
    std::string instruction;
};

struct Macro {
    std::string name;
    int mdtIndex;  // starting index in MDT
    int paramCount;
    std::vector<std::string> params;  // formal parameters
};

#endif
