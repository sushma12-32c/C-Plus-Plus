cmake_minimum_required(VERSION 3.22)
project(R22_T009 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wno-register -Werror=vla)
endif()

add_executable(longest_common_string
    ${CMAKE_CURRENT_LIST_DIR}/../../dynamic_programming/longest_common_string.cpp)
