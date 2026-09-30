cmake_minimum_required(VERSION 3.16)
project(TartarusEQL C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(root/include)

add_executable(TartarusEQL
    root/main.c
    root/model/table.c
)