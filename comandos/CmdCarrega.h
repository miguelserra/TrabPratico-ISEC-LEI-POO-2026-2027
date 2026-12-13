//
// Created by miguel on 15/11/2026.
//

#ifndef CMDCARREGA_H
#define CMDCARREGA_H
#include "Comando.h"


class CmdCarrega : public Comando{
public:
    CmdCarrega() = default;
    CmdCarrega( const CmdCarrega& outro ) = default;
    CmdCarrega& operator=( const CmdCarrega& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};

#endif //CMDCARREGA_H
