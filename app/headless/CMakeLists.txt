add_executable(ute-headless main.cpp)
target_link_libraries(ute-headless PRIVATE sasd-ute-application sasd-transport-memory)
target_compile_options(ute-headless PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Wconversion;-Wsign-conversion>)
if(BUILD_TESTING)
    add_test(NAME application.headless COMMAND ute-headless)
endif()
