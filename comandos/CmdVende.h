//
// Created by miguel on 15/11/2026.
//

#ifndef CMDVENDE_H
#define CMDVENDE_H
#include "Comando.h"


class CmdVende : public Comando{
public:
    CmdVende() = default;
    CmdVende( const CmdVende& outro ) = default;
    CmdVende& operator=( const CmdVende& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDVENDE_H
