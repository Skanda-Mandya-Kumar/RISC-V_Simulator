cmake_minimum_required(VERSION 3.16)
project(rv32 LANGUAGES CXX)
add_executable(rv32 src/main.cpp)
target_compile_features(rv32 PRIVATE cxx_std_17)
