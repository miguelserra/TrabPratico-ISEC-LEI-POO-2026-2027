//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_CMDFABRICA_H
#define PROJCLION_CMDFABRICA_H
#include "Comando.h"


class CmdFabrica : public Comando{
public:
    CmdFabrica();
    OutputComando executa(Simulador& simulador_ref, const string& argumentos) override;
    string ajuda() const override;

private:
    int num_linhas;
    int num_colunas;
};


#endif //PROJCLION_CMDFABRICA_H
