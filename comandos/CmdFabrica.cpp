//
// Created by miguel on 15/11/2026.
//

#include "CmdFabrica.h"

#include <sstream>

CmdFabrica::CmdFabrica(){}


Comando::OutputComando CmdFabrica::executa(Fabrica* pfabrica, const string& argumentos) {

    if (pfabrica != nullptr) {
        escreveOutput(false,"[FALHOU] Já existe uma fabrica associada ao simulador");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    if (!(iss_args >> num_linhas) || !(iss_args >> num_colunas)) {
        escreveOutput(false,"[FALHOU] numero de linhas e colunas devem ser valores inteiros entre 1 e 26");
        return obtemOutput();
    }

    try {
        pfabrica = new Fabrica(num_linhas, num_colunas);
        escreveOutput(true,"[SUCESSO] Fabrica criada!");
    } catch (invalid_argument erro) {
        escreveOutput(false, erro.what());
    }

    return obtemOutput();
}

string CmdFabrica::ajuda() const {
    return "";
}

