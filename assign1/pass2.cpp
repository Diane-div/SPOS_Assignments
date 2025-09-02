#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <string>
#include "assembler.h"

using namespace std;

unordered_map<string, Opcode> optab = {
    {"LDA", { "LDA", 0x00, 3 }},
    {"STA", { "STA", 0x0C, 3 }},
    {"ADD", { "ADD", 0x18, 3 }},
    {"SUB", { "SUB", 0x1C, 3 }},
    // same as pass1
};

unordered_map<string, int> symtab;

void loadSymTab() {
    ifstream symfile("symtab.txt");
    string symbol;
    int addr;
    while (symfile >> symbol >> hex >> addr) {
        symtab[symbol] = addr;
    }
}

void pass2() {
    ifstream icfile("intermediate.ic");
    ofstream objfile("machinecode.obj");

    loadSymTab();

    string line;
    while (getline(icfile, line)) {
        if (line.empty()) continue;
        istringstream iss(line);

        int lineNo;
        int loc;
        string label, opcode, operand;

        iss >> lineNo >> hex >> loc >> label >> opcode >> operand;

        if (opcode == "START" || opcode == "END") {
            continue; // ignore for machine code
        }

        if (optab.find(opcode) != optab.end()) {
            int opcodeValue = optab[opcode].code << 16;

            int operandAddr = 0;
            if (!operand.empty()) {
                if (symtab.find(operand) != symtab.end()) {
                    operandAddr = symtab[operand];
                } else {
                    operandAddr = stoi(operand, nullptr, 16); // literal
                }
            }

            int machineInst = opcodeValue | (operandAddr & 0xFFFF);
            objfile << hex << machineInst << endl;
        } else if (opcode == "WORD") {
            int val = stoi(operand);
            objfile << hex << val << endl;
        } else if (opcode == "BYTE") {
            if (operand[0] == 'C') {
                string str = operand.substr(2, operand.size() - 3);
                for (char c : str) {
                    objfile << hex << (int)c;
                }
                objfile << endl;
            } else if (operand[0] == 'X') {
                string hexstr = operand.substr(2, operand.size() - 3);
                objfile << hexstr << endl;
            }
        }
    }

    cout << "Pass 2 completed successfully.\n";
}

int main() {
    pass2();
    return 0;
}
