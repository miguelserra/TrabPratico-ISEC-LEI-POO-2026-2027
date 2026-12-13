//
// Created by miguel on 05/12/2026.
//

#ifndef CMDDESPEDE_H
#define CMDDESPEDE_H
#include "Comando.h"


class CmdDespede : public Comando{
public:
    CmdDespede() = default;
    CmdDespede( const CmdDespede& outro ) = default;
    CmdDespede& operator=( const CmdDespede& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};

#endif //CMDDESPEDE_H
