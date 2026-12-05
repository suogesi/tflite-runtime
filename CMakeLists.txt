cmake_minimum_required(VERSION 4.4.1)
project(runtime)

set(CMAKE_C_STANDARD 11)

add_executable(runtime)
target_include_directories(runtime PRIVATE
    "src"
    "src/struct"
)
target_sources(runtime PRIVATE
    "src/array.c"
    "src/interpret.c"
    "src/main.c"
    "src/type.c"
    "src/utils.c"
    "src/vector.c"
    "src/visit.c"
)
