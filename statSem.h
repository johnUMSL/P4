#ifndef STATSEM_H
#define STATSEM_H

#include <string>
#include <vector>
#include "tree.h"

// Variable entry for symbol table
struct Variable {
    std::string name;
    int lineNumber;
    bool used;
    
    Variable(const std::string& varName, int line) 
        : name(varName), lineNumber(line), used(false) {}
};

// Symbol Table class for managing variables
class SymbolTable {
private:
    std::vector<Variable> variables;
    
public:
    // Insert a variable definition - returns false if already exists
    bool insert(const std::string& varName, int lineNumber);
    
    // Verify a variable exists and mark it as used - returns false if not found
    bool verify(const std::string& varName, int lineNumber);
    
    // Check for unused variables and report warnings
    void checkVars();
    
    // Clear the symbol table
    void clear();
};

// Main static semantics function
void staticSemantics(TreeNode* root);

// Helper functions for tree traversal
void collectDefinitions(TreeNode* node, SymbolTable& st);
void checkUsage(TreeNode* node, SymbolTable& st);
bool isVarDefinitionContext(TreeNode* node);

#endif // STATSEM_H