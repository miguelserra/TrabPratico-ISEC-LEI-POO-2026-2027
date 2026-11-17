//
// Created by miguel on 15/11/2026.
//

#include "CmdFabrica.h"

#include <sstream>

CmdFabrica::CmdFabrica() {}


Comando::OutputComando CmdFabrica::executa(Simulador& simulador_ref, const string& argumentos) {

    if (simulador_ref.existeFabrica()) {
        escreveOutput(false,"[FALHOU] Já existe uma fabrica associada ao simulador");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    if (!(iss_args >> num_linhas) || !(iss_args >> num_colunas)) {
        escreveOutput(false,"[FALHOU] numero de linhas e colunas devem ser valores inteiros entre 1 e 26");
        return obtemOutput();
    }

    int res = simulador_ref.criaFabrica(num_linhas, num_colunas);
    switch(res) {
        case 1:
            escreveOutput(false,"[FALHOU] Número de linhas fora do intervalo de valores válidos");
            break; obtemOutput();
        case 2:
            escreveOutput(false,"[FALHOU] Número de colunas fora do intervalo de valores válidos");
            break; obtemOutput();
        case 3:
            escreveOutput(false,"[FALHOU] Número de posições geradas inferior à quantidade de depositos + crateras");
            break;
        default:
            escreveOutput(true,"[SUCESSO] Fabrica criada!");
            break;
    }

    return obtemOutput();
}

string CmdFabrica::ajuda() const {
    return "";
}

