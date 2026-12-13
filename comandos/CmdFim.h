//
// Created by miguel on 15/11/2026.
//

#ifndef CMDFIM_H
#define CMDFIM_H
#include "Comando.h"


class CmdFim : public Comando {
public:
    CmdFim() = default;
    CmdFim(const CmdFim& outro) = default;
    CmdFim& operator=(const CmdFim& outro) = default;

    OutputComando executa(SimuladorFabrica& pfab_ref, const string& argumentos) override;

    string ajuda(bool ajuda_completa) const override;
};


#endif //CMDFIM_H
