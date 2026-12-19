include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.18.0
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(pdf_engine_tests
        io/byte_source_test.cpp
        parser/lexer_test.cpp
)

target_link_libraries(pdf_engine_tests PRIVATE pdf_engine GTest::gtest_main project_warning)
target_include_directories(pdf_engine_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)

include(GoogleTest)
gtest_discover_tests(pdf_engine_tests)
