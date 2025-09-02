#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include "assembler.h"

using namespace std;

unordered_map<string, Opcode> optab = {
    {"LDA", { "LDA", 0x00, 3 }},
    {"STA", { "STA", 0x0C, 3 }},
    {"ADD", { "ADD", 0x18, 3 }},
    {"SUB", { "SUB", 0x1C, 3 }},
    // add more instructions as needed
};

unordered_map<string, int> symtab;
vector<IntermediateLine> intermediate;

int LOCCTR = 0;

void pass1(const string& filename) {
    ifstream source(filename);
    string line;
    int lineNo = 0;

    while (getline(source, line)) {
        lineNo++;

        if (line.empty() || line[0] == '.') continue; // skip comments

        string label, opcode, operand;
        istringstream iss(line);
        iss >> label >> opcode >> operand;

        // If no label, shift fields left
        if (optab.find(label) != optab.end() || label == "START" || label == "END" || label == "WORD" || label == "BYTE") {
            operand = opcode;
            opcode = label;
            label = "";
        }

        if (opcode == "START") {
            LOCCTR = stoi(operand, nullptr, 16);
            IntermediateLine il = {lineNo, label, opcode, operand, LOCCTR};
            intermediate.push_back(il);
            continue;
        }

        IntermediateLine il = {lineNo, label, opcode, operand, LOCCTR};

        if (!label.empty()) {
            if (symtab.find(label) != symtab.end()) {
                cout << "Error: Duplicate symbol " << label << endl;
                return;
            }
            symtab[label] = LOCCTR;
        }

        if (optab.find(opcode) != optab.end()) {
            LOCCTR += 3; // assuming all instructions are 3 bytes
        } else if (opcode == "WORD") {
            LOCCTR += 3;
        } else if (opcode == "BYTE") {
            if (operand[0] == 'C') {
                LOCCTR += operand.size() - 3; // subtract C' and '
            } else if (operand[0] == 'X') {
                LOCCTR += (operand.size() - 3) / 2;
            }
        } else if (opcode == "END") {
            intermediate.push_back(il);
            break;
        } else {
            cout << "Error: Invalid opcode " << opcode << endl;
            return;
        }

        intermediate.push_back(il);
    }

    // Write symbol table to file
    ofstream symfile("symtab.txt");
    for (auto& s : symtab) {
        symfile << s.first << "\t" << hex << s.second << endl;
    }
    symfile.close();

    // Write intermediate code to file
    ofstream icfile("intermediate.ic");
    for (auto& il : intermediate) {
        icfile << il.lineNo << "\t" << hex << il.loc << "\t" << il.label << "\t" << il.opcode << "\t" << il.operand << endl;
    }
    icfile.close();

    cout << "Pass 1 completed successfully.\n";
}

int main() {
    pass1("input.asm");
    return 0;
}
