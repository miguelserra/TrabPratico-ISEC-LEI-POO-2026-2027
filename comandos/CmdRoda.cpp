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

string CmdRoda::ajuda(bool ajuda_completa) const {

    string ajuda_base = "roda <lc> <dir>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'roda' - Muda a direção de saída da maquina que se encontra na posição indicada." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\t\t<dir> - caracter da direcao de saida (c,b,e,d)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\troda ce b"<<endl;

    return output.str();
}
