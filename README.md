# Lexical-Analyser
A Lexical Analyzer developed in C language that performs tokenization, symbol table management, and basic syntax/error checking for C programs.

## Overview

This project is a **Lexical Analyzer** developed using the **C programming language**.  
The analyzer reads a C source file and identifies different lexical tokens such as:

- Keywords
- Identifiers
- Operators
- Delimiters
- Numbers
- String Literals
- Character Constants

It also performs basic syntax validation and error detection.

---

# Features

## Token Identification
- Detects C Keywords
- Detects Identifiers
- Detects Operators
- Detects Delimiters
- Detects String Literals
- Detects Character Constants

## Number Recognition
- Decimal Numbers
- Binary Numbers
- Octal Numbers
- Hexadecimal Numbers
- Floating Point Numbers

## Error Detection
- Missing Semicolon Detection
- Invalid Identifier Detection
- Redeclaration Error Checking
- Variable Used Before Declaration
- Invalid Number Detection
- Unknown Symbol Detection

## Additional Functionalities
- Symbol Table Management
- Single-line Comment Handling
- Multi-line Comment Handling
- Preprocessor Directive Handling

---

# Technologies Used

- C Programming Language
- GCC Compiler
- File Handling
- String Manipulation
- Compiler Design Concepts

---

# Project Structure

```bash
C-Lexical-Analyzer/
│
├── input.c
├── lexical.c
├── README.md
