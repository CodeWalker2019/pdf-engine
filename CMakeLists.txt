cmake_minimum_required(VERSION 3.25)
project(pdf_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(project_warning INTERFACE)
target_compile_options(project_warning INTERFACE -Wall -Wextra -Wpedantic)

include(CTest)

add_subdirectory(src)

if (PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    add_subdirectory(tests)
endif()
