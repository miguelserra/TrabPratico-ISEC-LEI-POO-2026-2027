//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_TRATACOMANDOS_H
#define PROJCLION_TRATACOMANDOS_H
#include <string>

#include "Comando.h"

using namespace std;

class InterfaceControlo {
public:
    InterfaceControlo() = delete;
    static Comando* obtemComando(string comando_nome);
};


#endif //PROJCLION_TRATACOMANDOS_H
