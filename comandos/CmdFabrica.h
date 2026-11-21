//
// Created by miguel on 15/11/2026.
//

#ifndef CMDFABRICA_H
#define CMDFABRICA_H
#include "Comando.h"


class CmdFabrica : public Comando{
public:
    CmdFabrica();
    OutputComando executa(Fabrica* pfab, const string& argumentos) override;
    string ajuda() const override;

private:
    int num_linhas;
    int num_colunas;
};


#endif //CMDFABRICA_H
