//
// Created by miguel on 15/11/2026.
//

#include "CmdAvanca.h"

Comando::OutputComando CmdAvanca::executa(Fabrica *&pfab_ref, const string &argumentos) {

    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    int instantes;
    string texto_a_mais;

    if (!(iss_args >> instantes)) {
        escreveOutput(false,"[FALHOU] Numero ou formato de instantes introduzido invalido");
        return obtemOutput();
    }

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////
    ostringstream output;
    for (int t=0; t<instantes; ++t) {
        output << pfab_ref->avancaInstante();
    }

    escreveOutput(false, output.str());
    return obtemOutput();
}

string CmdAvanca::ajuda() const {
    return "";
}
