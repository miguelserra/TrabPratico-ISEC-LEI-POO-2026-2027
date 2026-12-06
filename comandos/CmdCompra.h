//
// Created by miguel on 15/11/2026.
//

#ifndef CMDCOMPRA_H
#define CMDCOMPRA_H
#include "Comando.h"


class CmdCompra : public Comando {
public:
    CmdCompra() = default;
    OutputComando executa(SimuladorFabrica& pfab_ref, const string& argumentos) override;
    string ajuda(bool ajuda_completa) const override;
};


#endif //CMDCOMPRA_H
