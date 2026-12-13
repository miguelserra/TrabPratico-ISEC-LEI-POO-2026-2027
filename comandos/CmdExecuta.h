//
// Created by miguel on 06/12/2026.
//

#ifndef CMDEXECUTA_H
#define CMDEXECUTA_H
#include "Comando.h"


class CmdExecuta : public Comando{
public:
    CmdExecuta() = default;
    CmdExecuta( const CmdExecuta& outro ) = default;
    CmdExecuta& operator=( const CmdExecuta& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDEXECUTA_H
