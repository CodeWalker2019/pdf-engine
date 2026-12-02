add_library(pdf_engine STATIC
        io/byte_source.cpp
)

target_include_directories(pdf_engine
        PUBLIC ${PROJECT_SOURCE_DIR}/include
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(pdf_engine PRIVATE project_warning)
