cmake_minimum_required(VERSION 4.4)
project(pdf_engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pdf_enigne main.cpp
        src/io/byte_source.hpp
        src/io/byte_source.cpp
        src/io/error_handling/error_handling.cpp
)

target_compile_options(pdf_engine PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
