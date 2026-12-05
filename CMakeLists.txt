cmake_minimum_required(VERSION 4.4.1)
project(runtime)

set(CMAKE_C_STANDARD 11)

add_executable(runtime)
target_include_directories(runtime PRIVATE
    "src"
    "src/struct"
    "src/type"
)
target_sources(runtime PRIVATE
    "src/type/array.c"
    "src/type/tables.c"
    "src/interpret.c"
    "src/main.c"
    "src/type.c"
    "src/utils.c"
    "src/visit.c"
)
