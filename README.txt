P4 - Complete Compiler Implementation
=====================================

This project implements a complete compiler that combines the functionality of P1 (Scanner), P2 (Parser), P3 (Static Semantics), and adds P4 (Code Generation) to produce executable assembly code for the provided virtual machine.

COMPILATION:
-----------
To build the compiler:
    make

This creates an executable named "compile"

INVOCATION:
----------
    compile [file]

Where:
- If no file is provided, reads from keyboard input (stdin)
- If file is provided, reads from file.fs25s1 (extension is implicit)

OUTPUT:
-------
- If reading from keyboard: produces a.asm
- If reading from file: produces file.asm

The output is assembly code for the VM accumulator machine that can be executed using the provided virtual machine interpreter.

FEATURES:
---------
1. Complete lexical analysis (P1 functionality)
   - Recognizes all tokens including identifiers, numbers, keywords, operators
   - Handles ** (multiplication) and // (division) operators
   - Supports @ comment @ syntax
   - Proper error reporting with line numbers

2. Syntax analysis (P2 functionality)
   - Builds complete parse tree
   - Implements full grammar for the language
   - Proper error reporting for syntax errors

3. Static semantic analysis (P3 functionality)
   - Variable declaration and usage checking
   - Scope analysis (global option implemented)
   - Semantic error detection and reporting

4. Code generation (P4 functionality)
   - Generates VM assembly code from parse tree
   - Implements all language constructs:
     * Variable declarations and assignments
     * Arithmetic expressions (+, -, **, //, unary -)
     * Input/output operations (scan, output)
     * Conditional statements (cond)
     * Loop statements (loop)
     * Relational operators (?le, ?ge, ?lt, ?gt, ==)
   - Automatic storage allocation for variables and temporaries
   - Proper temporary variable management

LANGUAGE SEMANTICS:
------------------
- All data is 2-byte signed integers
- Variables are globally scoped
- Arithmetic: +, -, ** (multiply), // (divide), unary -
- Relational: ?le (<=), ?ge (>=), ?lt (<), ?gt (>), == (equal)
- Control flow: cond (if without else), loop (while)
- I/O: scan (read), output (write)

TARGET LANGUAGE:
---------------
The compiler generates code for a simple accumulator-based virtual machine with instructions like:
- LOAD, STORE (data movement)
- ADD, SUB, MULT, DIV (arithmetic)
- READ, WRITE (I/O)
- BR, BRNEG, BRPOS, etc. (branching)
- STOP (program termination)

ARCHITECTURE:
------------
The compiler is modularized into separate components:
- scanner.cpp/h: Lexical analysis
- parser.cpp/h: Syntax analysis and parse tree construction
- tree.cpp/h: Parse tree data structures and utilities
- statSem.cpp/h: Static semantic analysis
- codeGen.cpp/h: Code generation and storage allocation
- main.cpp: Main driver program

ERROR HANDLING:
--------------
The compiler provides comprehensive error reporting for:
- Lexical errors (invalid characters, unterminated comments)
- Syntax errors (grammar violations)
- Semantic errors (undeclared variables, redeclarations)
- File I/O errors

TESTING:
-------
Test the compiler with various input programs and verify the generated assembly code runs correctly on the virtual machine interpreter.

AUTHOR NOTES:
------------
This implementation follows the specifications provided in the P4 assignment documents and integrates all previous project components into a complete working compiler.