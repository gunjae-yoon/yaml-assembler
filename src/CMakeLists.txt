add_library(yaml_assembler
    assembler.cpp
)

add_library(yaml_assembler::yaml_assembler ALIAS yaml_assembler)

target_include_directories(yaml_assembler
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(yaml_assembler
    PUBLIC yaml-cpp::yaml-cpp
)

target_compile_options(yaml_assembler PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)
