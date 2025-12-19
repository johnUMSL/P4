#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>
#include "token.h"

// Tree node structure for parse tree
struct TreeNode {
    std::string label;                    // Node label (nonterminal name)
    std::vector<Token> tokens;           // Stored tokens (identifiers, numbers, operators)
    std::vector<TreeNode*> children;     // Child nodes
    
    // Constructor
    TreeNode(const std::string& nodeLabel = "") : label(nodeLabel) {}
    
    // Destructor to clean up memory
    ~TreeNode() {
        for (TreeNode* child : children) {
            delete child;
        }
    }
    
    // Add a token to this node
    void addToken(const Token& token) {
        tokens.push_back(token);
    }
    
    // Add a child node
    void addChild(TreeNode* child) {
        if (child != nullptr) {
            children.push_back(child);
        }
    }
};

// Function to display tree in preorder traversal
void testTree(TreeNode* root, int depth = 0);

#endif // TREE_H