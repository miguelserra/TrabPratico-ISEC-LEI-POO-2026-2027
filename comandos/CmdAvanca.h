//
// Created by miguel on 15/11/2026.
//

#ifndef CMDAVANCA_H
#define CMDAVANCA_H
#include "Comando.h"


class CmdAvanca : public Comando{
public:
    CmdAvanca() = default;
    CmdAvanca( const CmdAvanca& outro ) = default;
    CmdAvanca& operator=( const CmdAvanca& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDAVANCA_H
