cmake_minimum_required(VERSION 3.15)
project(lab1_netpbm CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab1_netpbm
    main.cpp
    Image.cpp
    Exporter.cpp
    Shapes.cpp
    FloodFill.cpp
    Variant1.cpp
)

if (MSVC)
    target_compile_options(lab1_netpbm PRIVATE /W4 /WX)
else()
    target_compile_options(lab1_netpbm PRIVATE -Wall -Wextra -Werror -pedantic)
endif()

