cmake_minimum_required(VERSION 4.0)
project(dynlist)

set(CMAKE_C_STANDARD 23)

include_directories(include/)
add_compile_options(-O2)

add_executable(listarray
    src/main.c
    src/list_array_impl.c
)

add_executable(listlinked
    src/main.c
    src/list_linked_list_impl.c
)