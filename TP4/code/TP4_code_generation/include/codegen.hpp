#pragma once
#include "ir.hpp"

class CodeGenerator {
public:
    explicit CodeGenerator(const GeneratedIR& ir) : ir(ir) {}
    void writeAsm(const std::string& path);

private:
    void emit(const std::string& line);
    void gen_assignment(const AssignmentCode& a);
    void gen_compare(const CompareCodeIR& c);
    void gen_print(const PrintCodeIR& p);
    std::string operand(const std::string& value) const;

    const GeneratedIR& ir;
    std::string output;
};
