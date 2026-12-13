//
// Created by miguel on 15/11/2026.
//

#ifndef CMDAJUDA_H
#define CMDAJUDA_H
#include "Comando.h"


class CmdAjuda : public Comando{
public:
    CmdAjuda() = default;
    CmdAjuda( const CmdAjuda& outro ) = default;
    CmdAjuda& operator=( const CmdAjuda& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfabrica_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDAJUDA_H
