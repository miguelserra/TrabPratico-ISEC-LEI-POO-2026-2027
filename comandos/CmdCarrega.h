//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_CMDCARREGA_H
#define PROJCLION_CMDCARREGA_H
#include "Comando.h"


class CmdCarrega : public Comando {
public:
    CmdCarrega();
    OutputComando executa(Fabrica* pfabrica, const string &argumentos) override;
    string ajuda() const override;

private:
    int num_linhas;
    int num_colunas;

};

#endif //PROJCLION_CMDCARREGA_H
