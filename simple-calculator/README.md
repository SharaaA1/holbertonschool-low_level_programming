# Simple Calculator

A terminal-based interactive calculator written in C.

## Compile Command
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 calculator.c -o calculator

## Run Instructions
./calculator

## Supported Operations
- 1) Add
- 2) Subtract
- 3) Multiply
- 4) Divide
- 0) Quit

## Numeric Behavior
- Menu choices are read as integers.
- Arithmetic operations handle numeric operands and division by zero is safely checked.

## Known Limitations
- Non-numeric input (e.g., letters or symbols) is not handled in the mandatory version and may cause unexpected behavior.
