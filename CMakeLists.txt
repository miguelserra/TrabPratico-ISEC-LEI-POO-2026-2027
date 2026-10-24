cmake_minimum_required(VERSION 4.3)
project(ProjCLion)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProjCLion main.cpp
        Ecra.cpp
        Ecra.h
        Settings.h
        Fabrica.cpp
        Fabrica.h
        SimuladorFabricaEmMarte.cpp
        SimuladorFabricaEmMarte.h
        PainelEstado.cpp
        PainelEstado.h
        ItemFabrica.cpp
        ItemFabrica.h
        Maquina.cpp
        Maquina.h
        Engenheiro.cpp
        Engenheiro.h
        PosicaoAreaFabrica.cpp
        PosicaoAreaFabrica.h
)
