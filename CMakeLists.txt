cmake_minimum_required(VERSION 4.3)
add_compile_options(-Wall -Wextra )
project(ProjCLion)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProjCLion main.cpp
        Ecra.cpp
        Ecra.h
        Settings.h
        Fabrica.cpp
        Fabrica.h
        RepresentaFabrica.cpp
        RepresentaFabrica.h
        PosicaoFabrica.cpp
        PosicaoFabrica.h
        Random.cpp
        Random.h
)
