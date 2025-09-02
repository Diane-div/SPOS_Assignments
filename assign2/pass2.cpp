#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include "macroprocessor.h"

using namespace std;

unordered_map<string, Macro> MNT;
vector<MDTEntry> MDT;

void loadMNT() {
    ifstream mntfile("mnt.txt");
    string name;
    int index, paramCount;
    while (mntfile >> name >> index >> paramCount) {
        Macro macro;
        macro.name = name;
        macro.mdtIndex = index;
        macro.paramCount = paramCount;
        macro.params.clear();

        for (int i = 0; i < paramCount; ++i) {
            string param; mntfile >> param;
            macro.params.push_back(param);
        }
        MNT[name] = macro;
    }
}

void loadMDT() {
    ifstream mdtfile("mdt.txt");
    string line;
    while (getline(mdtfile, line)) {
        istringstream iss(line);
        int idx; iss >> idx;
        string instr;
        getline(iss, instr);
        instr.erase(instr.begin(), find_if(instr.begin(), instr.end(), [](int ch) { return !isspace(ch); }));
        MDT.push_back({idx, instr});
    }
}

vector<string> split(const string& str) {
    istringstream iss(str);
    vector<string> tokens;
    string temp;
    while (iss >> temp) tokens.push_back(temp);
    return tokens;
}

void pass2() {
    loadMNT();
    loadMDT();

    ifstream intermediate("intermediate.ic");
    ofstream expanded("expanded.asm");
    string line;

    while (getline(intermediate, line)) {
        if (line.empty()) continue;
        vector<string> tokens = split(line);

        if (tokens.empty()) continue;

        string firstToken = tokens[0];
        if (MNT.find(firstToken) != MNT.end()) {
            // Macro call found
            Macro macro = MNT[firstToken];

            // Collect actual parameters from tokens
            vector<string> actualParams;
            for (int i = 1; i < (int)tokens.size(); ++i) {
                actualParams.push_back(tokens[i]);
            }

            // Expand macro body from MDT
            int mdtStart = macro.mdtIndex + 1; // skip header line
            while (true) {
                MDTEntry entry = MDT[mdtStart++];
                if (entry.instruction == "MEND") break;

                string expandedLine = entry.instruction;

                // Replace formal params with actual params
                for (int i = 0; i < macro.paramCount; ++i) {
                    string formalParam = macro.params[i];
                    size_t pos;
                    while ((pos = expandedLine.find(formalParam)) != string::npos) {
                        expandedLine.replace(pos, formalParam.length(), actualParams[i]);
                    }
                }

                expanded << expandedLine << endl;
            }
        } else {
            // Normal line
            expanded << line << endl;
        }
    }

    cout << "Pass 2 completed: expanded.asm generated.\n";
}

int main() {
    pass2();
    return 0;
}
