//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_CMDAVANCA_H
#define PROJCLION_CMDAVANCA_H
#include "Comando.h"


class CmdAvanca : public Comando {
public:
    CmdAvanca() = default;
    OutputComando executa(Fabrica*& pfab_ref, const string& argumentos) override;
    string ajuda(bool ajuda_completa) const override;
};


#endif //PROJCLION_CMDAVANCA_H
