#ifndef SCANNER_H
#define SCANNER_H

#include <istream>
#include <string>
#include "token.h"

// External token type names for display
extern const std::string tokenNames[];

// External keywords array
extern const std::string keywords[];
extern const int NUM_KEYWORDS;

// Public function declaration - simplified interface
Token scanner(std::istream* inputStream);

#endif // SCANNER_H