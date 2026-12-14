cmake_minimum_required(VERSION 3.16)
project(TP4Compiler LANGUAGES CXX)

set(prior_tp_files src/scanner.l src/parser.yy src/ir.cpp)
set(missing_files "")
foreach(file IN LISTS prior_tp_files)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${file}")
        string(APPEND missing_files "\n  ${file}")
    endif()
endforeach()
if(missing_files)
    message(FATAL_ERROR "Add your previous TP files before building:${missing_files}\nSee README.md for the integration steps.")
endif()

find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)
bison_target(Parser src/parser.yy "${CMAKE_CURRENT_BINARY_DIR}/parser.tab.cpp"
    DEFINES_FILE "${CMAKE_CURRENT_BINARY_DIR}/parser.tab.hpp")
flex_target(Scanner src/scanner.l "${CMAKE_CURRENT_BINARY_DIR}/scanner.cpp")
add_flex_bison_dependency(Scanner Parser)
add_executable(compiler src/main.cpp src/ir.cpp src/codegen.cpp
    ${BISON_Parser_OUTPUTS} ${FLEX_Scanner_OUTPUTS})
target_compile_features(compiler PRIVATE cxx_std_17)
target_include_directories(compiler PRIVATE include "${CMAKE_CURRENT_BINARY_DIR}")
