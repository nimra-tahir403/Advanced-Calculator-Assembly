COAL Project: Advanced Calculator (x86-64 Assembly in VS Code)

A complete Computer Organization & Assembly Language (COAL) project written in pure x86-64 Assembly Language using Flat Assembler (FASM) for Visual Studio Code, featuring a visual calculator dashboard, x87 FPU scientific engine, 32-bit binary/hex/octal visualizer, bitwise ALU visualizer, and advanced math utilities.

## Project Structure

src/main.asm - Entry point, menu dispatcher & PE64 imports
src/data.inc - Visual UI templates, ANSI colors & memory buffers
src/io_ui.inc - Console I/O, input validation, visual LCD & history
src/math_ops.inc - Arithmetic, x87 FPU scientific, converter, bitwise & utilities
build.ps1 - One-click PowerShell build & run script
README.md - Project documentation

## How to Run in VS Code

1. Open the project folder in Visual Studio Code (File -> Open Folder).
2. Press Ctrl + Shift + B to run the default build task.
   Or open the VS Code terminal and run: .\build.ps1

## Features

1. Visual LCD & Keypad Dashboard
   Displays the last expression, result, and live 32-bit Binary (nibble-grouped), Hexadecimal, and Octal representations, or 64-bit IEEE-754 hex for floating-point results.

2. Basic Arithmetic
   Addition, Subtraction, Multiplication, Division with divide-by-zero protection, and Integer Modulo using cqo + idiv.

3. Scientific & Trigonometric (x87 FPU Hardware Instructions)
   Power x^y using fyl2x, frndint, f2xm1, fscale
   Square Root using fsqrt
   Factorial for 0 to 20 using 64-bit mul loop
   Sin, Cos, Tan in degrees using fldpi, fsin, fcos, fptan
   Natural Log ln(x) and Base-10 Log log10(x) using fyl2x
   Percentage (x% of y)

4. Number Base Converter & 32-Bit Visual Map
   Input in Decimal, Binary, Hexadecimal, or Octal and view all 4 bases plus a color-coded 32-bit bit map.

5. Bitwise & ALU Logic Visualizer
   Executes real CPU instructions (and, or, xor, not, shl, shr) and visualizes Operand A, Operand B, and Result bit-by-bit.

6. Advanced Math Utilities
   Quadratic Equation Solver (handles real & complex roots)
   Prime Number Checker (divisibility loop up to square root of n)
   Fibonacci Sequence Generator (up to 45 terms)

7. Calculation History Log
   Stores the last 10 calculations in a fixed memory buffer (10 x 128 bytes).

## Course

Computer Organization and Assembly Language (COAL)
Department of Computer Science, University of Layyah
Submitted by: Nimra Tahir (UL-BSCS(E)24-23)
Submitted to: Mr. Hafiz Arshad
