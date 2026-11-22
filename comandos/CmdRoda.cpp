//
// Created by miguel on 15/11/2026.
//

#include "CmdRoda.h"

Comando::OutputComando CmdRoda::executa(Fabrica*& pfab_ref, const string &argumentos) {

    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    string posicao;
    string dir;
    string texto_a_mais;

    iss_args >> posicao;
    iss_args >> dir;


    if (processaInput(pfab_ref, posicao) != 0) {
        escreveOutput(false,"[FALHOU] Posicao de fabrica invalida");
        return obtemOutput();
    }

    //usei string para contemplar input multi caracter
    if (dir != "c" && dir != "b" && dir != "e" && dir != "d") {
        escreveOutput(false,"[FALHOU] Direcao de saida invalida");
        return obtemOutput();
    }

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////7

    if (!pfab_ref->rodaMaquina(dir[0], obtemLinhaInput(), obtemColunaInput())) {
        escreveOutput(false,"[FALHA] Falha ao tentar rodar a maquina");
        return obtemOutput();
    }

    escreveOutput(true,"[SUCESSO] Maquina rodada");
    return obtemOutput();

}

string CmdRoda::ajuda() const {
    return "";
}
