//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_CMDRODA_H
#define PROJCLION_CMDRODA_H
#include "Comando.h"


class CmdRoda : public Comando{
public:
    CmdRoda() = default;
    CmdRoda( const CmdRoda& outro ) = default;
    CmdRoda& operator=( const CmdRoda& outro ) = default;

    OutputComando executa( SimuladorFabrica& pfab_ref, const string& argumentos ) override;

    string ajuda( bool ajuda_completa ) const override;
};


#endif //PROJCLION_CMDRODA_H
