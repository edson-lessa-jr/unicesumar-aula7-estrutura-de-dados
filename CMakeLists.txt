cmake_minimum_required(VERSION 3.20)
project(aula7_arvore_b C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include_directories(include)

add_executable(aula7_arvore_b
    main.c
    src/btree.c
    src/demos.c
    src/utils.c

)
