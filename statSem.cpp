#include <iostream>
#include <cstdlib>
#include "statSem.h"
#include "tree.h"
#include "token.h"

using namespace std;

// Insert a variable definition - returns false if already exists
bool SymbolTable::insert(const string &varName, int lineNumber)
{
    // Check if variable already exists
    for (const Variable &var : variables)
    {
        if (var.name == varName)
        {
            cout << "P3 ERROR: Duplicate definition of identifier '"
                 << varName
                 << "' encountered at line "
                 << lineNumber
                 << ".\nIdentifier must be declared only once within the current scope."
                 << endl;
            exit(1);
        }
    }

    // Add new variable
    variables.push_back(Variable(varName, lineNumber));
    return true;
}

// Verify a variable exists and mark it as used - returns false if not found
bool SymbolTable::verify(const string &varName, int lineNumber)
{
    for (Variable &var : variables)
    {
        if (var.name == varName)
        {
            var.used = true;
            return true;
        }
    }

    cout << "ERROR in P3: Variable '" << varName
         << "' used but not defined at line " << lineNumber << endl;
    exit(1);
}

// Check for unused variables and report warnings
void SymbolTable::checkVars()
{
    for (const Variable &var : variables)
    {
        if (!var.used)
        {
            cout << "WARNING in P3: Variable '" << var.name
                 << "' is defined at line " << var.lineNumber
                 << " but never used. " << endl;
        }
    }
}

// Clear the symbol table
void SymbolTable::clear()
{
    variables.clear();
}

// Check if a node represents a variable definition context
bool isVarDefinitionContext(TreeNode *node)
{
    if (node == nullptr)
        return false;

    // Variables are defined in <vars> and <varList> nodes
    return (node->label == "vars" || node->label == "varList" || node->label == "varlist");
}

// Collect all variable definitions from the parse tree
void collectDefinitions(TreeNode *node, SymbolTable &st)
{
    if (node == nullptr)
        return;

    // If this is a variable definition context, collect identifier tokens
    if (isVarDefinitionContext(node))
    {
        for (const Token &token : node->tokens)
        {
            if (token.tokenID == IDENT_TK)
            {
                st.insert(token.tokenInstance, token.lineNumber);
            }
        }
    }

    // Recursively process children
    for (TreeNode *child : node->children)
    {
        collectDefinitions(child, st);
    }
}

// Check variable usage in the parse tree
void checkUsage(TreeNode *node, SymbolTable &st)
{
    if (node == nullptr)
        return;

    // If this is NOT a variable definition context, check identifier usage
    if (!isVarDefinitionContext(node))
    {
        for (const Token &token : node->tokens)
        {
            if (token.tokenID == IDENT_TK)
            {
                st.verify(token.tokenInstance, token.lineNumber);
            }
        }
    }

    // Recursively process children
    for (TreeNode *child : node->children)
    {
        checkUsage(child, st);
    }
}

// Single-pass processing in program order
void processInOrder(TreeNode *node, SymbolTable &st)
{
    if (node == nullptr)
        return;

    // Process current node's tokens
    if (isVarDefinitionContext(node))
    {
        // Variable definition - add to symbol table
        for (const Token &token : node->tokens)
        {
            if (token.tokenID == IDENT_TK)
            {
                st.insert(token.tokenInstance, token.lineNumber);
            }
        }
    }
    else
    {
        // Variable usage - check if defined
        for (const Token &token : node->tokens)
        {
            if (token.tokenID == IDENT_TK)
            {
                st.verify(token.tokenInstance, token.lineNumber);
            }
        }
    }

    // Recursively process children in order
    for (TreeNode *child : node->children)
    {
        processInOrder(child, st);
    }
}

// Main static semantics function
void staticSemantics(TreeNode *root)
{
    if (root == nullptr)
    {
        cout << "ERROR in P3: Null parse tree" << endl;
        exit(1);
    }

    SymbolTable symbolTable;

    try
    {
        // Single pass: process definitions and usage in program order
        processInOrder(root, symbolTable);

        // Final check: report unused variables as warnings
        symbolTable.checkVars();
    }
    catch (const exception &e)
    {
        cout << "ERROR in P3: " << e.what() << endl;
        exit(1);
    }
}