# tp1: grammar and scanner

defines the grammar of our language and a flex scanner that turns source text into tokens.

- `code/grammar-KODJO-YADAV.txt`: the grammar
- `code/scanner.l`: the flex scanner (c++ mode)
- `code/input.txt`: sample input, `code/errors.txt`: input with lexical errors
- `submission/`: the two pdfs we handed in

## run

```sh
cd TP1/code
flex -o scanner.cpp scanner.l
c++ -std=c++17 scanner.cpp -o scanner
./scanner input.txt
```

prints one token per line; exits with 1 if there are lexical errors.
