#include <iostream>
#include <istream>
#include <string>
#include <cctype>
#include <stdexcept>
#include "token.h"
#include "scanner.h"

// Token type names for display (updated to match P1 Testing document format)
const std::string tokenNames[] = {
    "IDTk", "IntTk", "KwTk", "OpTk", "OpDelTk",
    "OpTk", "OpTk", "DivTk", "CommentTk", "EOFTk", "ErrorTk"
};

// Keywords array
const std::string keywords[] = {
    "go", "og", "loop", "int", "exit", "scan", 
    "output", "cond", "then", "set", "func", "program"
};
const int NUM_KEYWORDS = sizeof(keywords) / sizeof(keywords[0]);

// Global variables
std::istream* input = nullptr;
int currentLine = 1;
char currentChar = ' ';
bool eofReached = false;

// Function to check if string is a keyword
bool isKeyword(const std::string& str) {
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (str == keywords[i]) {
            return true;
        }
    }
    return false;
}

// Function to get next character from input
static char getNextChar() {
    if (eofReached) return EOF;
    
    char c = input->get();
    if (input->eof()) {
        eofReached = true;
        return EOF;
    }
    
    if (c == '\n') {
        currentLine++;
    }
    
    return c;
}


// Function to skip whitespace
static void skipWhitespace() {
    while (isspace(currentChar) && currentChar != EOF) {
        currentChar = getNextChar();
    }
}

// Function to read @ comment @
static Token readComment() {
    std::string tokenStr = "@";
    int tokenLine = currentLine;
    
    currentChar = getNextChar(); // consume first @
    
    // Read until closing @
    while (currentChar != '@' && currentChar != EOF) {
        tokenStr += currentChar;
        currentChar = getNextChar();
    }
    
    if (currentChar == '@') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        return Token(COMMENT_TK, tokenStr, tokenLine);
    } else {
        throw std::runtime_error("LEXICAL ERROR: Unterminated comment at line " + std::to_string(tokenLine));
    }
}

// Function to read an identifier or keyword
static Token readIdentifierOrKeyword() {
    std::string tokenStr = "";
    int tokenLine = currentLine;
    
    // Read first character (must be a letter)
    if (!isalpha(currentChar)) {
        throw std::runtime_error("LEXICAL ERROR: Expected letter at line " + std::to_string(currentLine));
    }
    
    // Build the identifier/keyword
    while (isalnum(currentChar) || currentChar == '_') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        
        // Limit to 8 characters
        if (tokenStr.length() >= 8) {
            break;
        }
    }
    
    // Check if it's a keyword
    if (isKeyword(tokenStr)) {
        return Token(KW_TK, tokenStr, tokenLine);
    }
    
    // Check if it's a valid identifier (must start with 'x')
    if (tokenStr[0] != 'x') {
        throw std::runtime_error("LEXICAL ERROR: Invalid identifier '" + tokenStr + "' at line " + std::to_string(tokenLine) + " (identifiers must start with 'x')");
    }
    
    return Token(IDENT_TK, tokenStr, tokenLine);
}

// Function to read a number
static Token readNumber() {
    std::string tokenStr = "";
    int tokenLine = currentLine;
    
    // Build the number
    while (isdigit(currentChar)) {
        tokenStr += currentChar;
        currentChar = getNextChar();
        
        // Limit to 8 digits
        if (tokenStr.length() >= 8) {
            break;
        }
    }
    
    return Token(NUM_TK, tokenStr, tokenLine);
}

// Function to read comparison operators (?xx)
static Token readComparisonOperator() {
    std::string tokenStr = "?";
    int tokenLine = currentLine;
    
    currentChar = getNextChar(); // consume '?'
    
    // Check for valid comparison operators
    if (currentChar == 'l') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        if (currentChar == 'e') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        } else if (currentChar == 't') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        }
    } else if (currentChar == 'g') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        if (currentChar == 'e') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        } else if (currentChar == 't') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        }
    } else if (currentChar == 'n') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        if (currentChar == 'e') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        }
    } else if (currentChar == 'e') {
        tokenStr += currentChar;
        currentChar = getNextChar();
        if (currentChar == 'q') {
            tokenStr += currentChar;
            currentChar = getNextChar();
            return Token(COMP_OP_TK, tokenStr, tokenLine);
        }
    }
    
    throw std::runtime_error("LEXICAL ERROR: Invalid comparison operator at line " + std::to_string(tokenLine));
}

// Main scanner function - simplified interface with automatic initialization
Token scanner(std::istream* inputStream) {
    // Initialize scanner state for this input stream
    static bool initialized = false;
    
    // Check if we need to initialize or reinitialize
    if (!initialized || input != inputStream) {
        input = inputStream;
        currentLine = 1;
        currentChar = ' ';
        eofReached = false;
        initialized = true;
        
        // Get first character
        currentChar = getNextChar();
    }
    
    if (eofReached) {
        return Token(EOF_TK, "", currentLine);
    }
    
    skipWhitespace();
    
    if (currentChar == EOF) {
        return Token(EOF_TK, "", currentLine);
    }
    
    int tokenLine = currentLine;
    
    // Identify token type based on first character
    if (isalpha(currentChar)) {
        // Identifier or keyword
        return readIdentifierOrKeyword();
    }
    else if (isdigit(currentChar)) {
        // Number
        return readNumber();
    }
    else if (currentChar == '?') {
        // Comparison operator
        return readComparisonOperator();
    }
    else if (currentChar == '@') {
        // Comment
        return readComment();
    }
    else if (currentChar == '*') {
        // Check for ** operator
        currentChar = getNextChar();
        if (currentChar == '*') {
            currentChar = getNextChar();
            return Token(MULT_TK, "**", tokenLine);
        } else {
            // Single * operator
            return Token(OP_TK, "*", tokenLine);
        }
    }
    else if (currentChar == '/') {
        // Check for // operator
        currentChar = getNextChar();
        if (currentChar == '/') {
            currentChar = getNextChar();
            return Token(DIV_TK, "//", tokenLine);
        } else {
            throw std::runtime_error("LEXICAL ERROR: Invalid character '/' at line " + std::to_string(tokenLine));
        }
    }
    else {
        // Single character delimiters and operators
        char ch = currentChar;
        currentChar = getNextChar();
        
        switch (ch) {
            case ':':
            case ';':
            case '(':
            case ')':
            case '{':
            case '}':
            case '[':
            case ']':
                return Token(DELIM_TK, std::string(1, ch), tokenLine);
            case '+':
            case '-':
            case '=':
                return Token(OP_TK, std::string(1, ch), tokenLine);
            default:
                throw std::runtime_error("LEXICAL ERROR: Invalid character '" + std::string(1, ch) + "' at line " + std::to_string(tokenLine));
        }
    }
}