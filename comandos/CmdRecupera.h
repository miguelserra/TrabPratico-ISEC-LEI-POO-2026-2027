//
// Created by miguel on 13/12/2026.
//

#ifndef CMDRECUPERA_H
#define CMDRECUPERA_H
#include "Comando.h"



class CmdRecupera : public Comando{
public:
    CmdRecupera() = default;
    CmdRecupera( const CmdRecupera& outro ) = default;
    CmdRecupera& operator=( const CmdRecupera& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};

#endif //CMDRECUPERA_H
