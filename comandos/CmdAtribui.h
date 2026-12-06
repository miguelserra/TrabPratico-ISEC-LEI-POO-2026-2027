//
// Created by miguel on 05/12/2026.
//

#ifndef CMDATRIBUI_H
#define CMDATRIBUI_H
#include "Comando.h"


class CmdAtribui : public Comando{
public:
    CmdAtribui() = default;
    OutputComando executa(SimuladorFabrica& pfab_ref, const string& argumentos) override;
    string ajuda(bool ajuda_completa) const override;
};


#endif //CMDATRIBUI_H
