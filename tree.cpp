#include <iostream>
#include <string>
#include "tree.h"

// Function to display tree in preorder traversal with indentation
void testTree(TreeNode* root, int depth) {
    if (root == nullptr) {
        return;
    }
    
    // Print indentation
    for (int i = 0; i < depth; i++) {
        std::cout << "  ";
    }
    
    // Print node label
    std::cout << root->label;
    
    // Print only specific tokens based on node type and context
    if (root->label == "read") {
        // For read nodes, only show the identifier token
        for (const Token& token : root->tokens) {
            if (token.tokenID == IDENT_TK) {
                std::cout << " ID:" << token.tokenInstance << ":" << token.lineNumber;
                break;
            }
        }
    } else if (root->label == "vars") {
        // For vars nodes, only show identifier and number tokens
        for (const Token& token : root->tokens) {
            if (token.tokenID == IDENT_TK) {
                std::cout << " ID:" << token.tokenInstance << ":" << token.lineNumber;
            } else if (token.tokenID == NUM_TK) {
                std::cout << " #:" << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    } else if (root->label == "varList" || root->label == "varlist") {
        // For varList and varlist nodes, only show identifier and number tokens
        for (const Token& token : root->tokens) {
            if (token.tokenID == IDENT_TK) {
                std::cout << " ID:" << token.tokenInstance << ":" << token.lineNumber;
            } else if (token.tokenID == NUM_TK) {
                std::cout << " #:" << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    } else if ((root->label == "N" || root->label == "M") && !root->tokens.empty()) {
        // For N and M nodes with operators, show the operator
        for (const Token& token : root->tokens) {
            if (token.tokenID == OP_TK) {
                std::cout << " Op:" << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    } else if (root->label == "R") {
        // For R nodes, show identifiers as ID and numbers as #
        for (const Token& token : root->tokens) {
            if (token.tokenID == IDENT_TK) {
                std::cout << " ID:" << token.tokenInstance << ":" << token.lineNumber;
            } else if (token.tokenID == NUM_TK) {
                std::cout << " #:" << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    } else if (root->label == "cond" || root->label == "loop") {
        // For cond and loop nodes, show identifier tokens
        for (const Token& token : root->tokens) {
            if (token.tokenID == IDENT_TK) {
                std::cout << " ID:" << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    } else if (root->label == "relational") {
        // For relational nodes, show comparison operators and double equals
        for (const Token& token : root->tokens) {
            if (token.tokenID == COMP_OP_TK) {
                std::cout << " " << token.tokenInstance << ":" << token.lineNumber;
            } else if (token.tokenID == OP_TK && token.tokenInstance == "=") {
                std::cout << " " << token.tokenInstance << ":" << token.lineNumber;
            }
        }
    }
    // For other nodes, don't print tokens (keywords, operators, delimiters)
    
    std::cout << std::endl;
    
    // Recursively print children
    for (TreeNode* child : root->children) {
        testTree(child, depth + 1);
    }
}