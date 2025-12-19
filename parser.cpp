#include <iostream>
#include <stdexcept>
#include <string>
#include "parser.h"
#include "scanner.h"
#include "token.h"
#include "tree.h"

// Global variables for parser state
static Token currentToken;
static std::istream* input = nullptr;

// Function to get next token from scanner
static void getNextToken() {
    currentToken = scanner(input);
}

// Error handling function
void parserError(const std::string& expected, const Token& found) {
    std::string message = "PARSER ERROR: Expected " + expected + 
                         " but found '" + found.tokenInstance + 
                         "' at line " + std::to_string(found.lineNumber);
    throw std::runtime_error(message);
}

// Helper function to check if current token matches expected token
static bool match(TokenType expectedType, const std::string& expectedValue = "") {
    if (currentToken.tokenID != expectedType) {
        return false;
    }
    if (!expectedValue.empty() && currentToken.tokenInstance != expectedValue) {
        return false;
    }
    return true;
}

// Helper function to consume expected token
static Token consume(TokenType expectedType, const std::string& expectedValue = "") {
    if (!match(expectedType, expectedValue)) {
        std::string expected = expectedValue.empty() ? 
            tokenNames[expectedType] : expectedValue;
        parserError(expected, currentToken);
    }
    Token consumed = currentToken;
    getNextToken();
    return consumed;
}

// Main parser function - entry point
TreeNode* parser(std::istream* inputStream) {
    input = inputStream;
    getNextToken(); // Get first token
    
    try {
        TreeNode* parseTree = program();
        
        // Check for EOF
        if (currentToken.tokenID != EOF_TK) {
            parserError("end of file", currentToken);
        }
        
        return parseTree;
    } catch (const std::exception& e) {
        throw; // Re-throw the exception
    }
}

// <program> -> go <vars> <block> exit
TreeNode* program() {
    TreeNode* node = new TreeNode("program");
    
    // Consume 'go' keyword
    if (!match(KW_TK, "go")) {
        parserError("'go'", currentToken);
    }
    node->addToken(consume(KW_TK, "go"));
    
    // Parse <vars>
    node->addChild(vars());
    
    // Parse <block>
    node->addChild(block());
    
    // Consume 'exit' keyword
    if (!match(KW_TK, "exit")) {
        parserError("'exit'", currentToken);
    }
    node->addToken(consume(KW_TK, "exit"));
    
    return node;
}

// <vars> -> empty | int identifier = integer <varList> :
TreeNode* vars() {
    TreeNode* node = new TreeNode("vars");
    
    // Check for 'int' keyword (start of variable declaration)
    if (match(KW_TK, "int")) {
        // Consume 'int'
        node->addToken(consume(KW_TK, "int"));
        
        // Consume identifier
        if (!match(IDENT_TK)) {
            parserError("identifier", currentToken);
        }
        node->addToken(consume(IDENT_TK));
        
        // Consume '='
        if (!match(OP_TK, "=")) {
            parserError("'='", currentToken);
        }
        node->addToken(consume(OP_TK, "="));
        
        // Consume integer
        if (!match(NUM_TK)) {
            parserError("integer", currentToken);
        }
        node->addToken(consume(NUM_TK));
        
        // Parse <varList>
        node->addChild(varList());
        
        // Consume ':'
        if (!match(DELIM_TK, ":")) {
            parserError("':'", currentToken);
        }
        node->addToken(consume(DELIM_TK, ":"));
    }
    // else empty production - return node with no children or tokens
    
    return node;
}

// <varList> -> identifier = integer <varList> | empty
TreeNode* varList() {
    // Check for identifier (start of variable in list)
    if (match(IDENT_TK)) {
        TreeNode* node = new TreeNode("varlist");
        
        // Consume identifier
        node->addToken(consume(IDENT_TK));
        
        // Consume '='
        if (!match(OP_TK, "=")) {
            parserError("'='", currentToken);
        }
        node->addToken(consume(OP_TK, "="));
        
        // Consume integer
        if (!match(NUM_TK)) {
            parserError("integer", currentToken);
        }
        node->addToken(consume(NUM_TK));
        
        // Parse <varList> recursively
        node->addChild(varList());
        
        return node;
    } else {
        // Empty production - return varList node
        TreeNode* node = new TreeNode("varList");
        return node;
    }
}

// <block> -> { <vars> <stats> }
TreeNode* block() {
    TreeNode* node = new TreeNode("block");
    
    // Consume '{'
    if (!match(DELIM_TK, "{")) {
        parserError("'{'", currentToken);
    }
    node->addToken(consume(DELIM_TK, "{"));
    
    // Parse <vars>
    node->addChild(vars());
    
    // Parse <stats>
    node->addChild(stats());
    
    // Consume '}'
    if (!match(DELIM_TK, "}")) {
        parserError("'}'", currentToken);
    }
    node->addToken(consume(DELIM_TK, "}"));
    
    return node;
}

// <stats> -> <stat> <mStat>
TreeNode* stats() {
    TreeNode* node = new TreeNode("stats");
    
    // Parse <stat>
    node->addChild(stat());
    
    // Parse <mStat>
    node->addChild(mStat());
    
    return node;
}

// <mStat> -> empty | <stat> <mStat>
TreeNode* mStat() {
    TreeNode* node = new TreeNode("mStat");
    
    // Check if we have another statement
    // First sets for <stat>: {scan, output, {, cond, loop, set}
    if (match(KW_TK, "scan") || match(KW_TK, "output") || match(DELIM_TK, "{") ||
        match(KW_TK, "cond") || match(KW_TK, "loop") || match(KW_TK, "set")) {
        
        // Parse <stat>
        node->addChild(stat());
        
        // Parse <mStat> recursively
        node->addChild(mStat());
    }
    // else empty production
    
    return node;
}

// <stat> -> <read> | <print> | <block> | <cond> | <loop> | <assign>
TreeNode* stat() {
    TreeNode* node = new TreeNode("stat");
    
    if (match(KW_TK, "scan")) {
        node->addChild(read());
    } else if (match(KW_TK, "output")) {
        node->addChild(print());
    } else if (match(DELIM_TK, "{")) {
        node->addChild(block());
    } else if (match(KW_TK, "cond")) {
        node->addChild(cond());
    } else if (match(KW_TK, "loop")) {
        node->addChild(loop());
    } else if (match(KW_TK, "set")) {
        node->addChild(assign());
    } else {
        parserError("statement", currentToken);
    }
    
    return node;
}

// <read> -> scan identifier :
TreeNode* read() {
    TreeNode* node = new TreeNode("read");
    
    // Consume 'scan'
    node->addToken(consume(KW_TK, "scan"));
    
    // Consume identifier
    if (!match(IDENT_TK)) {
        parserError("identifier", currentToken);
    }
    node->addToken(consume(IDENT_TK));
    
    // Consume ':'
    if (!match(DELIM_TK, ":")) {
        parserError("':'", currentToken);
    }
    node->addToken(consume(DELIM_TK, ":"));
    
    return node;
}

// <print> -> output <exp> :
TreeNode* print() {
    TreeNode* node = new TreeNode("print");
    
    // Consume 'output'
    node->addToken(consume(KW_TK, "output"));
    
    // Parse <exp>
    node->addChild(exp());
    
    // Consume ':'
    if (!match(DELIM_TK, ":")) {
        parserError("':'", currentToken);
    }
    node->addToken(consume(DELIM_TK, ":"));
    
    return node;
}

// <cond> -> cond [ identifier <relational> <exp> ] <stat>
TreeNode* cond() {
    TreeNode* node = new TreeNode("cond");
    
    // Consume 'cond'
    node->addToken(consume(KW_TK, "cond"));
    
    // Consume '['
    if (!match(DELIM_TK, "[")) {
        parserError("'['", currentToken);
    }
    node->addToken(consume(DELIM_TK, "["));
    
    // Consume identifier
    if (!match(IDENT_TK)) {
        parserError("identifier", currentToken);
    }
    node->addToken(consume(IDENT_TK));
    
    // Parse <relational>
    node->addChild(relational());
    
    // Parse <exp>
    node->addChild(exp());
    
    // Consume ']'
    if (!match(DELIM_TK, "]")) {
        parserError("']'", currentToken);
    }
    node->addToken(consume(DELIM_TK, "]"));
    
    // Parse <stat>
    node->addChild(stat());
    
    return node;
}

// <loop> -> loop [ identifier <relational> <exp> ] <stat>
TreeNode* loop() {
    TreeNode* node = new TreeNode("loop");
    
    // Consume 'loop'
    node->addToken(consume(KW_TK, "loop"));
    
    // Consume '['
    if (!match(DELIM_TK, "[")) {
        parserError("'['", currentToken);
    }
    node->addToken(consume(DELIM_TK, "["));
    
    // Consume identifier
    if (!match(IDENT_TK)) {
        parserError("identifier", currentToken);
    }
    node->addToken(consume(IDENT_TK));
    
    // Parse <relational>
    node->addChild(relational());
    
    // Parse <exp>
    node->addChild(exp());
    
    // Consume ']'
    if (!match(DELIM_TK, "]")) {
        parserError("']'", currentToken);
    }
    node->addToken(consume(DELIM_TK, "]"));
    
    // Parse <stat>
    node->addChild(stat());
    
    return node;
    
}

// <assign> -> set identifier = <exp> :
TreeNode* assign() {
    TreeNode* node = new TreeNode("assign");
    
    // Consume 'set'
    node->addToken(consume(KW_TK, "set"));
    
    // Consume identifier
    if (!match(IDENT_TK)) {
        parserError("identifier", currentToken);
    }
    node->addToken(consume(IDENT_TK));
    
    // Consume '='
    if (!match(OP_TK, "=")) {
        parserError("'='", currentToken);
    }
    node->addToken(consume(OP_TK, "="));
    
    // Parse <exp>
    node->addChild(exp());
    
    // Consume ':'
    if (!match(DELIM_TK, ":")) {
        parserError("':'", currentToken);
    }
    node->addToken(consume(DELIM_TK, ":"));
    
    return node;
}

// <relational> -> ?le | ?ge | ?lt | ?eq | = =
TreeNode* relational() {
    TreeNode* node = new TreeNode("relational");
    
    if (match(COMP_OP_TK)) {
        // Comparison operators: ?le, ?ge, ?lt, ?eq
        node->addToken(consume(COMP_OP_TK));
    } else if (match(OP_TK, "=")) {
        // Double equals operator (= =)
        node->addToken(consume(OP_TK, "="));
        
        // Must be followed by another =
        if (!match(OP_TK, "=")) {
            parserError("'=' (double equals)", currentToken);
        }
        node->addToken(consume(OP_TK, "="));
    } else {
        parserError("relational operator", currentToken);
    }
    
    return node;
}

// <exp> -> <M> ** <exp> | <M> // <exp> | <M>
TreeNode* exp() {
    TreeNode* node = new TreeNode("exp");
    
    // Parse <M> first (common prefix)
    node->addChild(M());
    
    // Check for ** or // operators
    if (match(MULT_TK, "**")) {
        node->addToken(consume(MULT_TK, "**"));
        node->addChild(exp());
    } else if (match(DIV_TK, "//")) {
        node->addToken(consume(DIV_TK, "//"));
        node->addChild(exp());
    }
    // else just <M> (third production)
    
    return node;
}

// <M> -> <N> + <M> | <N>
TreeNode* M() {
    TreeNode* node = new TreeNode("M");
    
    // Parse <N> first (common prefix)
    node->addChild(N());
    
    // Check for + operator - but put it in the N node instead
    if (match(OP_TK, "+")) {
        // Add the + operator to the first N child
        if (!node->children.empty()) {
            node->children[0]->addToken(consume(OP_TK, "+"));
        }
        node->addChild(M());
    }
    // else just <N>
    
    return node;
}

// <N> -> <R> - <N> | - <N> | <R>
TreeNode* N() {
    TreeNode* node = new TreeNode("N");
    
    // Check for unary minus first
    if (match(OP_TK, "-")) {
        node->addToken(consume(OP_TK, "-"));
        node->addChild(N());
    } else {
        // Parse <R> first
        node->addChild(R());
        
        // Check for binary minus
        if (match(OP_TK, "-")) {
            node->addToken(consume(OP_TK, "-"));
            node->addChild(N());
        }
        // else just <R>
    }
    
    return node;
}

// <R> -> ( <exp> ) | identifier | integer
TreeNode* R() {
    TreeNode* node = new TreeNode("R");
    
    if (match(DELIM_TK, "(")) {
        // ( <exp> )
        node->addToken(consume(DELIM_TK, "("));
        node->addChild(exp());
        if (!match(DELIM_TK, ")")) {
            parserError("')'", currentToken);
        }
        node->addToken(consume(DELIM_TK, ")"));
    } else if (match(IDENT_TK)) {
        // identifier
        node->addToken(consume(IDENT_TK));
    } else if (match(NUM_TK)) {
        // integer
        node->addToken(consume(NUM_TK));
    } else {
        parserError("'(', identifier, or integer", currentToken);
    }
    
    return node;
}