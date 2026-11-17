cmake_minimum_required(VERSION 4.3)
add_compile_options(-Wall -Wextra )
project(ProjCLion)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProjCLion main.cpp
        Ecra.cpp
        Ecra.h
        Settings.h
        Simulador.cpp
        Simulador.h
        InterfaceUtilizador2.cpp
        InterfaceUtilizador2.h
        PosicaoFabrica.cpp
        PosicaoFabrica.h
        func_auxiliares/Random.cpp
        func_auxiliares/Random.h
        comandos/Comando.cpp
        comandos/Comando.h
        comandos/InterfaceControlo.cpp
        comandos/InterfaceControlo.h
        comandos/CmdAvanca.cpp
        comandos/CmdAvanca.h
        comandos/CmdFabrica.cpp
)
