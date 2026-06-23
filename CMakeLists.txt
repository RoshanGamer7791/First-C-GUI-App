cmake_minimum_required(VERSION 4.3)
project(GTk_in_C C)

set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED gtk4)

add_executable(GTk_in_C
        main.c)

target_include_directories(GTk_in_C PRIVATE ${GTK4_INCLUDE_DIRS})
target_compile_options(GTk_in_C PRIVATE ${GTK4_CFLAGS_OTHER})

target_link_libraries(GTk_in_C PRIVATE ${GTK4_LIBRARIES})