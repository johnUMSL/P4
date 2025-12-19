#ifndef CODEGEN_H
#define CODEGEN_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "tree.h"

// Name generation types
typedef enum {VAR, LABEL} nameType;

// Code generation class
class CodeGenerator {
private:
    static int labelCounter;
    static int varCounter;
    std::ofstream outFile;
    std::vector<std::string> globalVars;
    std::vector<std::string> tempVars;
    
    // Helper functions
    std::string newName(nameType what);
    void generateCode(TreeNode* node);
    void generateStorage();
    
    // Node-specific code generation
    void genProgram(TreeNode* node);
    void genVars(TreeNode* node);
    void genBlock(TreeNode* node);
    void genStats(TreeNode* node);
    void genStat(TreeNode* node);
    void genRead(TreeNode* node);
    void genPrint(TreeNode* node);
    void genCond(TreeNode* node);
    void genLoop(TreeNode* node);
    void genAssign(TreeNode* node);
    void genExp(TreeNode* node);
    void genM(TreeNode* node);
    void genN(TreeNode* node);
    void genR(TreeNode* node);
    void genRelational(TreeNode* node);

public:
    CodeGenerator();
    ~CodeGenerator();
    
    // Main interface
    void generate(TreeNode* parseTree, const std::string& outputFileName);
};

#endif // CODEGEN_H