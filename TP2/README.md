# tp2: parser and ast

hand-written recursive-descent parser that builds an ast, prints it, writes it as a
graphviz graph (`ast.dot`) and runs semantic checks (scopes, types, constants).

- `code/phase2_parser_AST/`: our project
- `context/solution/`: reference solution from the course
- `submission/`: the report we handed in

## run

```sh
cd TP2/code/phase2_parser_AST
cmake -S . -B build && cmake --build build
cd build && ./compiler ../examples/gcd.txt
dot -Tpng ast.dot -o ast.png   # optional, needs graphviz
```

with no argument it reads `../read.txt`. `examples/` has one valid program and
one per error kind (lexical, syntax, semantic).
