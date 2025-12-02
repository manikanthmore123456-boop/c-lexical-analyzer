# c-lexical-analyzer
A lightweight and modular Lexical Analyzer implemented in C, designed to tokenize C source code into meaningful tokens.

📌 Features

Identifies and classifies:
* Keywords
* Identifiers
* Numeric constants
* Operators (single & multi-character)
* Special symbols
* Skips whitespaces and comments
* Produces clean, structured token output
* Modular code design with separate .c and .h files

📁 Project Structure
/c-lexical-analyzer
│── src/
│   ├── main.c
│   ├── lexer.c
│   ├── lexer.h
│── input/
│   └── sample.c
│── README.md
│── .gitignore
│── Makefile (optional)

🚀 How to Build & Run
    Compile
    gcc main.c lexer.c -o lexical_analyzer

Run
./lexical_analyzer sample.c
