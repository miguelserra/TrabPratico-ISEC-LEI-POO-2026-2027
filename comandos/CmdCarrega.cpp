//
// Created by miguel on 15/11/2026.
//

#include "CmdCarrega.h"

#include <sstream>

CmdCarrega::CmdCarrega(){}

Comando::OutputComando CmdCarrega::executa(Fabrica *&pfabrica_ref, const string &argumentos) {

    if (pfabrica_ref != nullptr) {
        escreveOutput(false,"[FALHOU] Já existe uma fabrica associada ao simulador");
        return obtemOutput();
    }

    string nome_ficheiro;
    istringstream iss_args(argumentos);
    if (!(iss_args >> nome_ficheiro)) {
        escreveOutput(false,"[FALHOU] Erro ao tentar ler o nome do ficheiro do mapa de fabrica");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    string texto_a_mais;
    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    try {
        pfabrica_ref = new Fabrica(nome_ficheiro);
        escreveOutput(true,"[SUCESSO] Fabrica criada!");
    } catch (invalid_argument& erro) {
        escreveOutput(false, erro.what());
    }

    return obtemOutput();
}



string CmdCarrega::ajuda() const {
    return "";
}