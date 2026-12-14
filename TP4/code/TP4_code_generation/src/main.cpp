#include "ast.hpp"
#include "ir.hpp"
#include "codegen.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Interface used by the earlier Bison starter.
extern int yyparse();
extern std::shared_ptr<Node> g_ast_root;

// Interface used by the Flex scanner.
using YY_BUFFER_STATE = struct yy_buffer_state*;
YY_BUFFER_STATE yy_scan_string(const char* text);
void yy_delete_buffer(YY_BUFFER_STATE buffer);

int main(int argc, char** argv) {
    if (argc > 3) {
        std::cerr << "Usage: compiler [input.txt] [output.asm]\n";
        return 2;
    }
    const std::string inputPath = argc > 1 ? argv[1] : "read.txt";
    const std::string outputPath = argc > 2 ? argv[2] : "output.asm";
    try {
        std::ifstream input(inputPath);
        if (!input) throw std::runtime_error("Cannot open " + inputPath);
        std::ostringstream stream;
        stream << input.rdbuf();
        const std::string source = stream.str();

        struct ScannerBuffer {
            YY_BUFFER_STATE state;
            ~ScannerBuffer() { yy_delete_buffer(state); }
        } buffer{yy_scan_string(source.c_str())};

        if (yyparse() != 0) return 1;
        auto ir = IntermediateCodeGen(g_ast_root).get();
        CodeGenerator(ir).writeAsm(outputPath);
        std::cout << "Wrote " << outputPath << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
