cmake_minimum_required(VERSION 3.20)

project(yaml_assembler
    VERSION 0.1.0
    DESCRIPTION "YAML loading and assembling library using yaml-cpp"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(YAML_ASSEMBLER_BUILD_EXAMPLES "Build examples" ON)

find_package(yaml-cpp REQUIRED)
# yaml-cpp < 0.8 only exports the non-namespaced target "yaml-cpp"
if(NOT TARGET yaml-cpp::yaml-cpp AND TARGET yaml-cpp)
  add_library(yaml-cpp::yaml-cpp ALIAS yaml-cpp)
endif()

add_subdirectory(src)

if(YAML_ASSEMBLER_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()