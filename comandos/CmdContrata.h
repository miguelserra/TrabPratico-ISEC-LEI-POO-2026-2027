//
// Created by miguel on 15/11/2026.
//

#ifndef CMDCONTRATA_H
#define CMDCONTRATA_H
#include "Comando.h"


class CmdContrata : public Comando {
public:
    CmdContrata() = default;
    OutputComando executa(SimuladorFabrica& pfab_ref, const string& argumentos) override;
    string ajuda(bool ajuda_completa) const override;
};


#endif //CMDCONTRATA_H
