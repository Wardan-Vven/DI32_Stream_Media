aux_source_directory(. SRCS)
add_executable(tmms ${SRCS})
target_link_libraries(tmms PRIVATE base)
set_target_properties(tmms PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")