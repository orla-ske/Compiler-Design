# compiler-design

compiler project for the formal languages & architecture course at isep, group 4
(orlando kodjo, anshuman krishna yadav, houssem ben chaabane).

each tp builds one stage of a compiler for a small c-like language, from the
scanner up to nasm code generation.

| tp | stage | readme |
|----|-------|--------|
| tp1 | grammar and flex scanner | [TP1/README.md](TP1/README.md) |
| tp2 | recursive-descent parser, ast, semantic checks | [TP2/README.md](TP2/README.md) |
| tp3 | bison parser and intermediate representation | [TP3/README.md](TP3/README.md) |
| tp4 | nasm code generation | [TP4/README.md](TP4/README.md) |

## layout

every tp folder follows the same layout:

```
TPn/
├── code/         our source code
├── context/      course material (subject pdf, starter code); the pdfs, zips and binaries are not pushed
├── submission/   what we handed in
└── reports/      reports and team notes (when there are any)
```

## requirements

a c++17 compiler, cmake 3.16+, flex, and bison 3.x (on macos: `brew install bison`,
the system bison 2.3 is too old). tp4 also needs nasm and `ld` on linux x86-64.
