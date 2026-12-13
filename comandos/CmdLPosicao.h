//
// Created by miguel on 15/11/2026.
//

#ifndef CMDLPOSICAO_H
#define CMDLPOSICAO_H
#include "Comando.h"


class CmdLPosicao : public Comando{
public:
    CmdLPosicao() = default;
    CmdLPosicao( const CmdLPosicao& outro ) = default;
    CmdLPosicao& operator=( const CmdLPosicao& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //CMDLPOSICAO_H
