//
// Created by miguel on 15/11/2026.
//

#ifndef CMDFABRICA_H
#define CMDFABRICA_H
#include "Comando.h"


class CmdFabrica : public Comando {
public:
    CmdFabrica() = default;
    CmdFabrica(const CmdFabrica& outro) = default;
    CmdFabrica& operator=(const CmdFabrica& outro) = default;

    OutputComando executa(SimuladorFabrica& pfab_ref, const string& argumentos) override;

    string ajuda(bool ajuda_completa) const override;
};


#endif //CMDFABRICA_H
