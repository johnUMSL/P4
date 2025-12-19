#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "token.h"
#include "parser.h"
#include "tree.h"
#include "statSem.h"
#include "codeGen.h"

using namespace std;

// Error handling function (adapted from P1)
static void exitError(const string &s) {
    cout << s << endl;
    exit(1);
}

// P4 compiler invocation
int invoke(int argc, char *argv[]) {
    if (argc > 2)
        exitError("Too many arguments");

    string base = (argc == 2) ? string(argv[1]) : string("a");
    string outputFile = base + ".asm";

    istream *in = &cin;
    ifstream infile;
    if (argc == 2) {
        string filename = base + ".fs25s1";  // Use .fs25s1 extension as specified
        infile.open(filename);
        if (!infile)
            exitError("Program error file not found");  // Match expected error message
        cout << "Reading from file: " << filename << endl;
        in = &infile;
        outputFile = base + ".asm";
    } else {
        cout << "Reading from keyboard (Ctrl+D to end):" << endl;
        outputFile = "a.asm";
    }

    // Run the complete compiler pipeline
    try {
        // Parse and build parse tree
        TreeNode* parseTree = parser(in);
        
        // Run static semantics analysis
        staticSemantics(parseTree);
        
        // Generate target code
        CodeGenerator codeGen;
        codeGen.generate(parseTree, outputFile);
        
        cout << "Compilation successful. Output written to " << outputFile << endl;
        
        // Clean up memory
        delete parseTree;
        
    } catch (const std::exception& e) {
        if (infile.is_open()) {
            infile.close();
        }
        exitError("ERROR: " + string(e.what()));
    }

    if (infile.is_open()) {
        infile.close();
    }

    return 0;
}

int main(int argc, char *argv[]) {
    return invoke(argc, argv);
}