//
// Created by miguel on 06/12/2026.
//

#ifndef CMDMELHORA_H
#define CMDMELHORA_H
#include "Comando.h"


class CmdMelhora : public Comando{
public:
    CmdMelhora() = default;
    CmdMelhora( const CmdMelhora& outro ) = default;
    CmdMelhora& operator=( const CmdMelhora& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDMELHORA_H
