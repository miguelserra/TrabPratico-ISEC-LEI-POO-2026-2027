//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_CMDESTADO_H
#define PROJCLION_CMDESTADO_H
#include "Comando.h"


class CmdEstado : public Comando{
public:
    CmdEstado() = default;
    CmdEstado( const CmdEstado& outro ) = default;
    CmdEstado& operator=( const CmdEstado& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};

#endif //PROJCLION_CMDESTADO_H
