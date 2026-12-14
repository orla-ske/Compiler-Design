# tp4: code generation

connects the scanner, bison parser and ir generator from tp3 to a nasm backend, then
finishes the backend (arithmetic, comparisons, printing) so programs compile to
x86-64 executables.

- `code/TP4_code_generation/`: starter project from the course; its `README.md` has
  the full instructions
- `context/`: subject pdf and the prebuilt reference compilers (not pushed)

status: not started yet, the code folder is still the starter.

## run (linux x86-64)

```sh
cd TP4/code/TP4_code_generation
cmake -S . -B build && cmake --build build
./build/compiler read.txt output.asm
nasm -f elf64 output.asm -o output.o && ld output.o -o program && ./program
```
