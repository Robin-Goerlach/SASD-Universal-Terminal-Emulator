# The allocation replacement exists only in this test executable. No fault
# injection state or overrides enter the static libraries or headless program.
add_executable(ute-allocation-tests allocation_failure_test.cpp allocation_probe.cpp)
target_link_libraries(ute-allocation-tests PRIVATE sasd-ute-application sasd-transport-memory)
target_compile_options(ute-allocation-tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Wconversion;-Wsign-conversion>)
add_test(NAME integration.allocation COMMAND ute-allocation-tests)
