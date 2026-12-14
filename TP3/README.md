# tp3: bison parser and ir

replaces the hand-written parser with a bison grammar (`src/parser.yy`) fed by the
flex scanner, then generates three-address intermediate code (task 05: if/else,
while, print) and prints the ast, the ir, the symbol table and the string constants.

- `code/TP3_BisonParser_IR/`: our project, with test programs in `tests/`
- `reports/`: the report source and a note on the team change
- `submission/`: the pdf we handed in

## run

```sh
cd TP3/code/TP3_BisonParser_IR
cmake -S . -B build && cmake --build build
cd build && ./compiler ../tests/if_else.txt
```

with no argument it reads `../read.txt`. needs bison 3.x; on macos cmake picks up
homebrew's bison automatically. the `tests/err_*.txt` files must fail with exit code 1,
the others must succeed.
