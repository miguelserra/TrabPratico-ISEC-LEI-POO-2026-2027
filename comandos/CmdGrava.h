//
// Created by miguel on 13/12/2026.
//

#ifndef CMDGRAVA_H
#define CMDGRAVA_H
#include "Comando.h"

class CmdGrava : public Comando{
public:
    CmdGrava() = default;
    CmdGrava( const CmdGrava& outro ) = default;
    CmdGrava& operator=( const CmdGrava& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};

#endif //CMDGRAVA_H
