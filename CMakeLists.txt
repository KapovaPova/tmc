cmake_minimum_required(VERSION 3.20)
project(main)

set(CMAKE_CXX_STANDARD 23)

add_executable(main main.cpp
        ProgramBuilder.cpp
        ProgramBuilder.h
        types.h
        generator.cpp
        generator.h
        machine.cpp
        machine.h
        encode.cpp
        encode.h
        decode.cpp
        decode.h)
