#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// Token type enumeration
enum TokenType {
    IDENT_TK,      // Identifier token
    NUM_TK,        // Number token
    KW_TK,         // Keyword token
    OP_TK,         // Single character operator
    DELIM_TK,      // Delimiter
    COMP_OP_TK,    // Comparison operator (?le, ?ge, etc.)
    MULT_TK,       // ** operator
    DIV_TK,        // // operator
    COMMENT_TK,    // @ comment @
    EOF_TK,        // End of file token
    ERROR_TK       // Error token
};

// Token structure
struct Token {
    TokenType tokenID;      // Token type
    std::string tokenInstance;  // Token string value
    int lineNumber;         // Line number where token was found
    
    // Constructor
    Token(TokenType id = ERROR_TK, const std::string& instance = "", int line = 0)
        : tokenID(id), tokenInstance(instance), lineNumber(line) {}
};

// Token type names for display
extern const std::string tokenNames[];

// Keywords array for lookup
extern const std::string keywords[];
extern const int NUM_KEYWORDS;

// Function to check if a string is a keyword
bool isKeyword(const std::string& str);

// Function to get keyword token type
TokenType getKeywordType(const std::string& str);

#endif // TOKEN_H