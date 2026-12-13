//
// Created by miguel on 15/11/2026.
//

#ifndef TRATACOMANDOS_H
#define TRATACOMANDOS_H
#include <string>

#include "Comando.h"

using namespace std;

class InterfaceComandos{
public:
    InterfaceComandos() = delete;
    static Comando* criaComando( string comando_nome );
    static Comando::OutputComando processaComando( SimuladorFabrica& simulador_ref, const string& texto );
};


#endif //TRATACOMANDOS_H
