
# Compiler Design Programs

A collection of C implementations of fundamental compiler construction concepts, including lexical analysis, grammar transformations, parsing techniques, intermediate code generation, and code optimization.

## Topics Covered

| S.No. | Topic | Description |
|---|---|---|
| 1 | Lexical Analysis | Token identification and lexical processing |
| 2 | String Operations | String manipulation and processing |
| 3 | FIRST and FOLLOW | Computation of FIRST and FOLLOW sets |
| 4 | Left Recursion Elimination | Elimination of left recursion from grammars |
| 5 | Left Factoring | Transformation of context-free grammars |
| 6 | Recursive Descent Parsing | Implementation of recursive descent parsers |
| 7 | LL(1) Parsing | Predictive parsing using LL(1) techniques |
| 8 | LR Parsing | Implementation of LR and LR(0) parsers |
| 9 | Operator Precedence Parsing | Parsing using operator precedence relations |
| 10 | Intermediate Code Generation | Generation of Three Address Code (TAC) |
| 11 | Code Optimization | Implementation of basic code optimization techniques |
| 12 | File Operations | File handling and input processing |

## Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Code Editor:** Visual Studio Code
- **Version Control:** Git and GitHub

## Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or any C-compatible code editor

### Compilation

Compile a C source file using GCC:

```bash
gcc filename.c -o program
```

### Execution

**Windows (PowerShell):**

```powershell
.\program.exe
```

**Linux/macOS:**

```bash
./program
```

Replace `filename.c` with the source file you want to compile.

## Repository Structure

```text
Compiler-Design-Programs/
│
├── lexical_analyzer.c
├── first_follow.c
├── first_follow01.c
├── left_recursion_01.c
├── left_factoring.c
├── left_factoring_01.c
├── recursive_descend.c
├── ll1.c
├── ll1final.c
├── lr.c
├── lr0.c
├── lr0final.c
├── operator_precedence.c
├── tac.c
├── code_optimization.c
├── string_operations.c
├── file_operations.c
├── input.c
│
├── .gitignore
└── README.md
```

*The repository includes additional implementations and alternative versions of several programs.*

## Learning Objectives

- Understand the fundamental phases of compiler construction.
- Implement lexical analysis and syntax analysis techniques.
- Work with context-free grammars and parsing algorithms.
- Generate intermediate representations of source code.
- Explore basic code optimization techniques.

## Author

**Anvesha**

---

⭐ *A collection of practical implementations for learning and exploring compiler construction concepts.*
