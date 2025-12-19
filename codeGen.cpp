#include "codeGen.h"
#include "token.h"
#include <sstream>

// Static member initialization
int CodeGenerator::labelCounter = 0;
int CodeGenerator::varCounter = 0;

CodeGenerator::CodeGenerator() {
    labelCounter = 0;
    varCounter = 0;
}

CodeGenerator::~CodeGenerator() {
    if (outFile.is_open()) {
        outFile.close();
    }
}

std::string CodeGenerator::newName(nameType what) {
    std::stringstream ss;
    if (what == VAR) {
        ss << "t" << varCounter++;
    } else {
        ss << "L" << labelCounter++;
    }
    return ss.str();
}

void CodeGenerator::generate(TreeNode* parseTree, const std::string& outputFileName) {
    outFile.open(outputFileName);
    if (!outFile.is_open()) {
        throw std::runtime_error("Error: Cannot create output file " + outputFileName);
    }
    
    // Generate code for the parse tree
    generateCode(parseTree);
    
    // Add STOP instruction
    outFile << "STOP" << std::endl;
    
    // Generate storage allocation
    generateStorage();
    
    outFile.close();
}

void CodeGenerator::generateCode(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    
    // Handle different node types
    if (node->label == "program") {
        genProgram(node);
    } else if (node->label == "vars") {
        genVars(node);
    } else if (node->label == "block") {
        genBlock(node);
    } else if (node->label == "stats") {
        genStats(node);
    } else if (node->label == "mStat") {
        // mStat is just a container, process children
        for (TreeNode* child : node->children) {
            generateCode(child);
        }
    } else if (node->label == "stat") {
        genStat(node);
    } else if (node->label == "read") {
        genRead(node);
    } else if (node->label == "print") {
        genPrint(node);
    } else if (node->label == "cond") {
        genCond(node);
    } else if (node->label == "loop") {
        genLoop(node);
    } else if (node->label == "assign") {
        genAssign(node);
    } else if (node->label == "exp") {
        genExp(node);
    } else if (node->label == "M") {
        genM(node);
    } else if (node->label == "N") {
        genN(node);
    } else if (node->label == "R") {
        genR(node);
    } else if (node->label == "relational") {
        genRelational(node);
    } else {
        // For other nodes (varList, etc.), just process children
        for (TreeNode* child : node->children) {
            generateCode(child);
        }
    }
}

void CodeGenerator::genProgram(TreeNode* node) {
    // Program: go <vars> <block> exit
    // Process vars and block
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
}

void CodeGenerator::genVars(TreeNode* node) {
    // Collect variable names for storage allocation
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            globalVars.push_back(token.tokenInstance);
        }
    }
    
    // Process children (varList)
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
}

void CodeGenerator::genBlock(TreeNode* node) {
    // Block: { <vars> <stats> }
    // Process vars and stats
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
}

void CodeGenerator::genStats(TreeNode* node) {
    // Stats: <stat> <mStat>
    // Process all children
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
}

void CodeGenerator::genStat(TreeNode* node) {
    // Stat is a container, process children
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
}

void CodeGenerator::genRead(TreeNode* node) {
    // Read: scan identifier :
    // Find the identifier token
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            outFile << "READ " << token.tokenInstance << std::endl;
            break;
        }
    }
}

void CodeGenerator::genPrint(TreeNode* node) {
    // Print: output <exp> :
    // First evaluate the expression (result in ACC)
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
    // Then write the result
    std::string tempVar = newName(VAR);
    tempVars.push_back(tempVar);
    outFile << "STORE " << tempVar << std::endl;
    outFile << "WRITE " << tempVar << std::endl;
}

void CodeGenerator::genCond(TreeNode* node) {
    // Cond: cond [ identifier <relational> <exp> ] <stat>
    // Structure: identifier, relational, exp, stat
    
    std::string label = newName(LABEL);
    std::string tempVar = newName(VAR);
    tempVars.push_back(tempVar);
    
    // Evaluate right side expression first
    if (node->children.size() >= 2) {
        generateCode(node->children[1]); // exp
        outFile << "STORE " << tempVar << std::endl;
    }
    
    // Load left side (identifier from tokens)
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            outFile << "LOAD " << token.tokenInstance << std::endl;
            break;
        }
    }
    
    // Subtract right side from left side
    outFile << "SUB " << tempVar << std::endl;
    
    // Generate appropriate branch based on relational operator
    if (node->children.size() >= 1) {
        TreeNode* relNode = node->children[0];
        for (const Token& token : relNode->tokens) {
            if (token.tokenID == COMP_OP_TK) {
                if (token.tokenInstance == "?le") {
                    outFile << "BRPOS " << label << std::endl;
                } else if (token.tokenInstance == "?ge") {
                    outFile << "BRNEG " << label << std::endl;
                } else if (token.tokenInstance == "?lt") {
                    outFile << "BRZPOS " << label << std::endl;
                } else if (token.tokenInstance == "?gt") {
                    outFile << "BRZNEG " << label << std::endl;
                }
            } else if (token.tokenID == OP_TK && token.tokenInstance == "=") {
                // Handle == (double equals)
                outFile << "BRNEG " << label << std::endl;
                outFile << "BRPOS " << label << std::endl;
            }
        }
    }
    
    // Generate code for the statement
    if (node->children.size() >= 3) {
        generateCode(node->children[2]); // stat
    }
    
    // Place the label
    outFile << label << ": NOOP" << std::endl;
}

void CodeGenerator::genLoop(TreeNode* node) {
    // Loop: loop [ identifier <relational> <exp> ] <stat>
    
    std::string startLabel = newName(LABEL);
    std::string endLabel = newName(LABEL);
    std::string tempVar = newName(VAR);
    tempVars.push_back(tempVar);
    
    // Start of loop
    outFile << startLabel << ": NOOP" << std::endl;
    
    // Evaluate right side expression first
    if (node->children.size() >= 2) {
        generateCode(node->children[1]); // exp
        outFile << "STORE " << tempVar << std::endl;
    }
    
    // Load left side (identifier from tokens)
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            outFile << "LOAD " << token.tokenInstance << std::endl;
            break;
        }
    }
    
    // Subtract right side from left side
    outFile << "SUB " << tempVar << std::endl;
    
    // Generate appropriate branch based on relational operator
    if (node->children.size() >= 1) {
        TreeNode* relNode = node->children[0];
        for (const Token& token : relNode->tokens) {
            if (token.tokenID == COMP_OP_TK) {
                if (token.tokenInstance == "?le") {
                    outFile << "BRPOS " << endLabel << std::endl;
                } else if (token.tokenInstance == "?ge") {
                    outFile << "BRNEG " << endLabel << std::endl;
                } else if (token.tokenInstance == "?lt") {
                    outFile << "BRZPOS " << endLabel << std::endl;
                } else if (token.tokenInstance == "?gt") {
                    outFile << "BRZNEG " << endLabel << std::endl;
                }
            } else if (token.tokenID == OP_TK && token.tokenInstance == "=") {
                // Handle == (double equals)
                outFile << "BRNEG " << endLabel << std::endl;
                outFile << "BRPOS " << endLabel << std::endl;
            }
        }
    }
    
    // Generate code for the statement
    if (node->children.size() >= 3) {
        generateCode(node->children[2]); // stat
    }
    
    // Jump back to start
    outFile << "BR " << startLabel << std::endl;
    
    // End label
    outFile << endLabel << ": NOOP" << std::endl;
}

void CodeGenerator::genAssign(TreeNode* node) {
    // Assign: set identifier = <exp> :
    
    // First collect the identifier as a variable if not already collected
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            // Check if this variable is already in globalVars
            bool found = false;
            for (const std::string& var : globalVars) {
                if (var == token.tokenInstance) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                globalVars.push_back(token.tokenInstance);
            }
            break;
        }
    }
    
    // First evaluate the expression (result in ACC)
    for (TreeNode* child : node->children) {
        generateCode(child);
    }
    
    // Store result in the identifier
    for (const Token& token : node->tokens) {
        if (token.tokenID == IDENT_TK) {
            outFile << "STORE " << token.tokenInstance << std::endl;
            break;
        }
    }
}

void CodeGenerator::genExp(TreeNode* node) {
    // Exp: <M> ** <exp> | <M> // <exp> | <M>
    
    if (node->children.size() == 1) {
        // Just <M>
        generateCode(node->children[0]);
    } else if (node->children.size() == 2) {
        // <M> op <exp>
        // Evaluate left side first
        generateCode(node->children[0]);
        
        // Save left result
        std::string tempVar = newName(VAR);
        tempVars.push_back(tempVar);
        outFile << "STORE " << tempVar << std::endl;
        
        // Evaluate right side
        generateCode(node->children[1]);
        
        // Perform operation
        for (const Token& token : node->tokens) {
            if (token.tokenID == MULT_TK) {
                // ** multiplication: ACC = right, tempVar = left
                // Need: ACC = left * right
                std::string tempVar2 = newName(VAR);
                tempVars.push_back(tempVar2);
                outFile << "STORE " << tempVar2 << std::endl; // save right
                outFile << "LOAD " << tempVar << std::endl;   // load left
                outFile << "MULT " << tempVar2 << std::endl;  // left * right
            } else if (token.tokenID == DIV_TK) {
                // // division: ACC = right, tempVar = left
                // Need: ACC = left / right
                std::string tempVar2 = newName(VAR);
                tempVars.push_back(tempVar2);
                outFile << "STORE " << tempVar2 << std::endl; // save right
                outFile << "LOAD " << tempVar << std::endl;   // load left
                outFile << "DIV " << tempVar2 << std::endl;   // left / right
            }
        }
    }
}

void CodeGenerator::genM(TreeNode* node) {
    // M: <N> + <M> | <N>
    
    if (node->children.size() == 1) {
        // Just <N>
        generateCode(node->children[0]);
    } else if (node->children.size() == 2) {
        // <N> + <M>
        // Evaluate left side first
        generateCode(node->children[0]);
        
        // Save left result
        std::string tempVar = newName(VAR);
        tempVars.push_back(tempVar);
        outFile << "STORE " << tempVar << std::endl;
        
        // Evaluate right side
        generateCode(node->children[1]);
        
        // Add left to right (ACC = right + left)
        outFile << "ADD " << tempVar << std::endl;
    }
}

void CodeGenerator::genN(TreeNode* node) {
    // N: <R> - <N> | - <N> | <R>
    
    if (node->children.size() == 1) {
        // Check if it's unary minus or just <R>
        bool hasUnaryMinus = false;
        for (const Token& token : node->tokens) {
            if (token.tokenID == OP_TK && token.tokenInstance == "-") {
                hasUnaryMinus = true;
                break;
            }
        }
        
        generateCode(node->children[0]);
        
        if (hasUnaryMinus) {
            // Negate the result
            std::string tempVar = newName(VAR);
            tempVars.push_back(tempVar);
            outFile << "STORE " << tempVar << std::endl;
            outFile << "LOAD 0" << std::endl;
            outFile << "SUB " << tempVar << std::endl;
        }
    } else if (node->children.size() == 2) {
        // <R> - <N>
        // Evaluate left side first
        generateCode(node->children[0]);
        
        // Save left result
        std::string tempVar = newName(VAR);
        tempVars.push_back(tempVar);
        outFile << "STORE " << tempVar << std::endl;
        
        // Evaluate right side
        generateCode(node->children[1]);
        
        // Subtract right from left (ACC = left - right)
        std::string tempVar2 = newName(VAR);
        tempVars.push_back(tempVar2);
        outFile << "STORE " << tempVar2 << std::endl; // save right
        outFile << "LOAD " << tempVar << std::endl;   // load left
        outFile << "SUB " << tempVar2 << std::endl;   // left - right
    }
}

void CodeGenerator::genR(TreeNode* node) {
    // R: ( <exp> ) | identifier | integer
    
    if (node->children.size() > 0) {
        // ( <exp> )
        generateCode(node->children[0]);
    } else {
        // identifier or integer
        for (const Token& token : node->tokens) {
            if (token.tokenID == IDENT_TK) {
                outFile << "LOAD " << token.tokenInstance << std::endl;
            } else if (token.tokenID == NUM_TK) {
                outFile << "LOAD " << token.tokenInstance << std::endl;
            }
        }
    }
}

void CodeGenerator::genRelational(TreeNode* /* node */) {
    // Relational operators are handled in cond and loop
    // This function shouldn't generate code by itself
}

void CodeGenerator::generateStorage() {
    // Generate storage for global variables
    for (const std::string& var : globalVars) {
        outFile << var << " 0" << std::endl;
    }
    
    // Generate storage for temporary variables
    for (const std::string& var : tempVars) {
        outFile << var << " 0" << std::endl;
    }
}