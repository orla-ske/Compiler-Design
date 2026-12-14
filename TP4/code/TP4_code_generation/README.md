# TP4 · Put your compiler together

Connect the Flex scanner, Bison parser, and intermediate representation (IR)
generator from your earlier TPs to the supplied NASM backend. Get
`read.txt` running first, then finish the three TODOs in the NASM backend.

## 1. Connect your earlier work

Copy your `scanner.l`, `parser.yy`, and `ir.cpp` into `src/` before
configuring CMake. After copying them, your project should look like this:

```text
TP4/
  CMakeLists.txt           supplied build configuration
  read.txt                 supplied checkpoint program
  src/
    main.cpp               supplied integration driver
    codegen.cpp            supplied backend with three TODOs
    scanner.l              your Flex scanner
    parser.yy              your Bison grammar and AST actions
    ir.cpp                 your IR generator
  include/
    codegen.hpp            supplied backend interface
    tokens.hpp             supplied token definitions
    ast.hpp                supplied AST definitions
    ir.hpp                 supplied IR types and generator interface
```

Use the supplied headers if they match your earlier work. If you extended
your token, AST, or IR types, merge those changes into the corresponding
headers and check the interfaces below. CMake generates the scanner and
parser from your Flex and Bison sources.

- **Scanner.** Reuse the Flex scanner you connected to Bison. If your earlier
  scanner only collected tokens in a list, adapt it to return Bison token IDs
  and provide token values in the form your parser expects. The build
  generates `parser.tab.hpp` for the scanner to include.
- **Parser and AST.** The driver expects a successful `yyparse()` call to
  return zero and leave the AST in `g_ast_root`. If you use a different
  Bison API, adapt the parser call and AST handoff in `src/main.cpp`.
- **IR.** `IntermediateCodeGen(root).get()` returns a `GeneratedIR` with
  `code`, `identifiers`, and `constants`. Include variables and temporaries
  in `identifiers`. A copy has an empty `AssignmentCode::op`. A comparison
  jumps when true and falls through when false. An integer print carries an
  operand, and a string print carries a key in `constants`. Adapt the
  backend interface if your IR uses different conventions.

## 2. Run the integration checkpoint

Use Linux x86-64 with a C++ compiler, CMake 3.16, Flex, Bison,
NASM, and the ELF64 linker `ld`. Run these commands from `TP4/`.

```sh
cmake -S . -B build &&
    cmake --build build &&
    ./build/compiler read.txt output.asm &&
    nasm -f elf64 output.asm -o output.o &&
    ld output.o -o program &&
    ./program
```

The compiler should report `Wrote output.asm`. The generated executable
should exit successfully without printing anything. In the supplied input,
`int a = 3;` only assigns a value. If your grammar requires declarations
and assignments to be separate, use these two lines in `read.txt`.

```text
int a;
a = 3;
```

Get this checkpoint working before editing the backend TODOs.

## 3. Finish `src/codegen.cpp`

1. **Arithmetic.** Emit `+`, `-`, `*`, and signed division. Leave the
   result in `rax` for the supplied store. Values are signed 64-bit integers,
   and division truncates toward zero.
2. **Comparisons.** Handle `==`, `!=`, `<`, `<=`, `>`, and `>=`. Use signed
   comparisons and jump to the IR target when the condition is true. Reuse
   the supplied emitters for labels and unconditional jumps.
3. **Printing.** In `gen_print()`, use the type and operand from the IR.
   Put the integer value in `rax` and call `_print_num`, or put the string
   address in `rax` and call `_print_string`. Both routines add a newline.

## 4. Verify the completed compiler

Save this program as `verify.txt` in `TP4/`. If your grammar uses different
syntax for the same constructs, adapt the example to your grammar.

```text
int x;
x = (2 + 3) * 4;
print(x);

x = (0 - 7) / 2;
print(x);

if (x < 0) {
    prints("negative");
} else {
    prints("unexpected");
}

if (x >= 0) {
    prints("unexpected");
} else {
    prints("done");
}
```

Rebuild the compiler, generate fresh assembly, assemble and link it, then
run the executable.

```sh
cmake --build build &&
    ./build/compiler verify.txt output.asm &&
    nasm -f elf64 output.asm -o output.o &&
    ld output.o -o program &&
    ./program
```

The generated executable should print these four lines in this order.

```text
20
-3
negative
done
```


## 5. Submit and your compiler

- Submit your complete source project and its build instructions.
- In your report, identify any changes you made to connect your earlier
  stages to the starter.