# Custom 12-Bit Assembler (C System Programming)

## Overview
This project is a system-level assembler written in **C (ANSI standard)**. It translates assembly language programs into machine code for a custom 12-bit CPU architecture. The assembler implements a **two-pass algorithm** to handle symbol resolution, address calculation, and binary encoding.

## Key Features
* **Two-Pass Translation**:
    * **First Pass**: Symbol table generation, syntax verification, and memory allocation for code/data.
    * **Second Pass**: Binary encoding of instructions, operand resolution, and file generation.
* **Macro Support**: Includes a pre-processor to handle macro definitions and expansion.
* **Complex Memory Management**: Manages Instruction Counter (IC) and Data Counter (DC) to separate executable code from data segments.
* **Custom Encoding**: Outputs object files in **Base64** format representing the 12-bit memory word layout.
* **Error Handling**: Robust parsing engine that detects and reports syntax errors, undefined symbols, and addressing mode violations.

## Build & Usage
Compile the project using the provided Makefile:
```bash
make
```

Run the assembler on a source file (omitting the .as extension):
```bash
./assembler tests/test1
```

## Output
For a source file `test1.as`, the assembler generates:
* `test1.am`: Intermediate file after macro expansion.
* `test1.ob`: Object file (machine code in Base64).
* `test1.ent`: Entry symbols table.
* `test1.ext`: External symbols references.
