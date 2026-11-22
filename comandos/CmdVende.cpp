//
// Created by miguel on 15/11/2026.
//

#include "CmdVende.h"

Comando::OutputComando CmdVende::executa(Fabrica *&pfab_ref, const string &argumentos) {

    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    string posicao;
    string texto_a_mais;

    if (processaInput(pfab_ref, posicao) != 0) {
        escreveOutput(false,"[FALHOU] Posicao de fabrica invalida");
        return obtemOutput();
    }

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    if (!pfab_ref->vendeMaquina(obtemLinhaInput(), obtemColunaInput())) {
        escreveOutput(false,"[FALHA] Falha ao tentar vender a maquina");
        return obtemOutput();
    }

    escreveOutput(true,"[SUCESSO] Maquina vendida");
    return obtemOutput();
}

string CmdVende::ajuda() const {
    return "";
}
