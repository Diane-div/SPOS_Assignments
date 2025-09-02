#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <string>
#include "macroprocessor.h"

using namespace std;

unordered_map<string, Macro> MNT;
vector<MDTEntry> MDT;

bool inMacroDef = false;
string currentMacroName;
int mdtIndex = 0;  // MDT line counter

void pass1(const string& filename) {
    ifstream source(filename);
    ofstream intermediate("intermediate.ic");
    string line;

    vector<string> paramList;

    while (getline(source, line)) {
        if (line.empty()) continue;

        istringstream iss(line);
        string word;
        iss >> word;

        if (word == "MACRO") {
            inMacroDef = true;
            continue;  // next line will have macro name and params
        }

        if (inMacroDef) {
            // First line after MACRO defines macro header
            currentMacroName = word;
            string param;
            paramList.clear();

            while (iss >> param) {
                // parameters assumed to be &ARG style
                paramList.push_back(param);
            }

            // Add macro to MNT
            Macro macro;
            macro.name = currentMacroName;
            macro.mdtIndex = mdtIndex;
            macro.paramCount = (int)paramList.size();
            macro.params = paramList;
            MNT[currentMacroName] = macro;

            // Store macro header in MDT (optional)
            MDT.push_back({mdtIndex++, line});  // could store header line
            continue;
        }

        if (word == "MEND") {
            MDT.push_back({mdtIndex++, line});
            inMacroDef = false;
            continue;
        }

        if (inMacroDef) {
            // Store macro body lines in MDT
            MDT.push_back({mdtIndex++, line});
        } else {
            // Outside macro definition - write line to intermediate file
            intermediate << line << endl;
        }
    }

    // Write MNT and MDT to files
    ofstream mntfile("mnt.txt");
    for (auto& [name, macro] : MNT) {
        mntfile << name << " " << macro.mdtIndex << " " << macro.paramCount << " ";
        for (auto& p : macro.params) {
            mntfile << p << " ";
        }
        mntfile << endl;
    }
    mntfile.close();

    ofstream mdtfile("mdt.txt");
    for (auto& entry : MDT) {
        mdtfile << entry.index << " " << entry.instruction << endl;
    }
    mdtfile.close();

    cout << "Pass 1 completed: MNT, MDT and intermediate code generated.\n";
}

int main() {
    pass1("input.asm");
    return 0;
}
