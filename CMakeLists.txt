cmake_minimum_required(VERSION 4.3)
project(dataStruct C)

set(CMAKE_C_STANDARD 23)

add_library(dataStruct STATIC library.c
        linearTable/main.c
        SingleList/main.c
        DoubleLinkedTable/main.c)
