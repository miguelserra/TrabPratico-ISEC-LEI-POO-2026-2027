cmake_minimum_required(VERSION 4.3)
add_compile_options(-Wall -Wextra )
project(SimuladorFabricaEmMarte)

set(CMAKE_CXX_STANDARD 20)

add_executable(SimuladorFabricaEmMarte main.cpp
        Ecra.cpp
        Ecra.h
        Settings.h
        Fabrica.cpp
        Fabrica.h
        SimuladorFabrica.cpp
        SimuladorFabrica.h
        comandos/Comando.cpp
        comandos/Comando.h
        comandos/CmdAjuda.cpp
        comandos/CmdAjuda.h
        comandos/InterfaceControlo.cpp
        comandos/InterfaceControlo.h
        comandos/CmdFabrica.cpp
        comandos/CmdFabrica.h
        comandos/CmdCarrega.cpp
        comandos/CmdCarrega.h
        comandos/CmdAvanca.cpp
        comandos/CmdAvanca.h
        comandos/CmdCompra.cpp
        comandos/CmdCompra.h
        comandos/CmdVende.cpp
        comandos/CmdVende.h
        comandos/CmdRoda.cpp
        comandos/CmdRoda.h
        comandos/CmdLPosicao.cpp
        comandos/CmdLPosicao.h
        maquinas/Maquina.cpp
        maquinas/Maquina.h
        maquinas/Silo.cpp
        maquinas/Silo.h
        maquinas/Perfuradora.cpp
        maquinas/Perfuradora.h
        maquinas/Transportador.cpp
        maquinas/Transportador.h
        maquinas/Refinaria.cpp
        maquinas/Refinaria.h
        maquinas/Oficina.cpp
        maquinas/Oficina.h
        maquinas/Lancador.cpp
        maquinas/Lancador.h
        itens/Item.cpp
        itens/Item.h
        auxiliares/Tradutor.cpp
        auxiliares/Tradutor.h
        auxiliares/Random.cpp
        auxiliares/Random.h
        terrenos/Terreno.cpp
        terrenos/Terreno.h
        terrenos/Solo.cpp
        terrenos/Solo.h
        terrenos/Deposito.cpp
        terrenos/Deposito.h
        terrenos/Cratera.cpp
        terrenos/Cratera.h
)
