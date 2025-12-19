#ifndef PARSER_H
#define PARSER_H

#include <istream>
#include "token.h"
#include "tree.h"

// Main parser function - entry point
TreeNode* parser(std::istream* inputStream);

// Nonterminal parsing functions
TreeNode* program();
TreeNode* vars();
TreeNode* varList();
TreeNode* block();
TreeNode* stats();
TreeNode* mStat();
TreeNode* stat();
TreeNode* read();
TreeNode* print();
TreeNode* cond();
TreeNode* loop();
TreeNode* assign();
TreeNode* relational();
TreeNode* exp();
TreeNode* M();
TreeNode* N();
TreeNode* R();

// Error handling function
void parserError(const std::string& expected, const Token& found);

#endif // PARSER_H