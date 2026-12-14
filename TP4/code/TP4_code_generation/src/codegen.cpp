#include "codegen.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace {
std::vector<std::string> sorted_keys(const std::unordered_map<std::string, std::string>& map) {
    std::vector<std::string> keys;
    for (const auto& entry : map) keys.push_back(entry.first);
    std::sort(keys.begin(), keys.end());
    return keys;
}
}

void CodeGenerator::emit(const std::string& line) {
    output += line + '\n';
}

std::string CodeGenerator::operand(const std::string& value) const {
    if (ir.identifiers.count(value)) return "qword [rel " + value + "]";
    std::int64_t number = 0;
    const auto end = value.data() + value.size();
    const auto parsed = std::from_chars(value.data(), end, number);
    if (parsed.ec == std::errc{} && parsed.ptr == end)
        return std::to_string(number);
    throw std::runtime_error("Unknown operand or out-of-range integer: " + value);
}

void CodeGenerator::gen_assignment(const AssignmentCode& a) {
    if (!ir.identifiers.count(a.var))
        throw std::runtime_error("Assignment to undeclared variable: " + a.var);
    emit("    mov rax, " + operand(a.left));

    if (!a.op.empty()) {
        // TODO 1: Load the right operand and emit +, -, *, or signed /.
        // Leave the result in rax so the supplied store can write it.
        throw std::runtime_error("TP4 TODO: binary operation " + a.op);
    }

    emit("    mov [rel " + a.var + "], rax");
}

void CodeGenerator::gen_compare(const CompareCodeIR& c) {
    // TODO 2: Load the operands, compare them, and jump to c.jump if true.
    // The following IR instruction handles the false path.
    throw std::runtime_error("TP4 TODO: comparison " + c.operation);
}

void CodeGenerator::gen_print(const PrintCodeIR& p) {
    // TODO 3: Handle integer and string print instructions.
    // The supplied routines take an integer value or string address in rax.
    throw std::runtime_error("TP4 TODO: printing " + p.type);
}

void CodeGenerator::writeAsm(const std::string& path) {
    output.clear();
    emit("section .bss");
    for (const auto& name : sorted_keys(ir.identifiers)) emit(name + ": resq 1");
    emit("_print_buffer: resb 32");

    emit("section .rodata");
    for (const auto& name : sorted_keys(ir.constants)) {
        std::string bytes;
        for (unsigned char ch : ir.constants.at(name))
            bytes += std::to_string(ch) + ", ";
        emit(name + ": db " + bytes + "10, 0");
    }

    emit("section .text");
    emit("global _start");
    emit("_start:");
    for (const auto& inst : ir.code.code) {
        switch (inst->kind()) {
        case IRKind::Assignment: gen_assignment(static_cast<const AssignmentCode&>(*inst)); break;
        case IRKind::Compare: gen_compare(static_cast<const CompareCodeIR&>(*inst)); break;
        case IRKind::Print: gen_print(static_cast<const PrintCodeIR&>(*inst)); break;
        case IRKind::Jump: emit("    jmp " + static_cast<const JumpCode&>(*inst).dist); break;
        case IRKind::Label: emit(static_cast<const LabelCode&>(*inst).label + ":"); break;
        }
    }

    emit(R"(    mov eax, 60
    xor edi, edi
    syscall

; Supplied runtime. Input: signed integer in rax.
_print_num:
    lea rsi, [rel _print_buffer + 31]
    mov byte [rsi], 10
    mov r8d, 1
    xor r9d, r9d
    test rax, rax
    jns .magnitude
    mov r9d, 1
    neg rax                         ; interpret magnitude as unsigned (including INT64_MIN)
.magnitude:
    mov r10d, 10
.digit:
    xor edx, edx
    div r10
    add dl, '0'
    dec rsi
    mov [rsi], dl
    inc r8
    test rax, rax
    jnz .digit
    test r9d, r9d
    jz .write
    dec rsi
    mov byte [rsi], '-'
    inc r8
.write:
    mov rdx, r8
    mov eax, 1
    mov edi, 1
    syscall
    ret

; Supplied runtime. Input: address of a newline-terminated, NUL-ended string in rax.
_print_string:
    mov rsi, rax
    xor edx, edx
.count:
    cmp byte [rsi + rdx], 0
    je .write
    inc rdx
    jmp .count
.write:
    mov eax, 1
    mov edi, 1
    syscall
    ret
)");
    // Open the output only after all IR instructions have been lowered.
    std::ofstream file(path);
    if (!(file << output)) throw std::runtime_error("Cannot write " + path);
}
