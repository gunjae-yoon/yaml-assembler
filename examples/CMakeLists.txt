add_executable(example_basic basic.cpp)
target_link_libraries(example_basic PRIVATE yaml_assembler::yaml_assembler)

# Copy sample YAML files next to the built binary.
configure_file(data/base.yaml     ${CMAKE_CURRENT_BINARY_DIR}/data/base.yaml     COPYONLY)
configure_file(data/database.yaml ${CMAKE_CURRENT_BINARY_DIR}/data/database.yaml COPYONLY)
configure_file(data/logging.yaml  ${CMAKE_CURRENT_BINARY_DIR}/data/logging.yaml  COPYONLY)
configure_file(data/nested.yaml   ${CMAKE_CURRENT_BINARY_DIR}/data/nested.yaml   COPYONLY)
configure_file(data/overlay.yaml  ${CMAKE_CURRENT_BINARY_DIR}/data/overlay.yaml  COPYONLY)
configure_file(data/root.yaml     ${CMAKE_CURRENT_BINARY_DIR}/data/root.yaml     COPYONLY)
configure_file(data/value.yaml    ${CMAKE_CURRENT_BINARY_DIR}/data/value.yaml    COPYONLY)
