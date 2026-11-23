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

    iss_args >> posicao;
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

string CmdVende::ajuda(bool ajuda_completa) const {

    string ajuda_base = "vende <lc>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'vende' - Vende a máquina que se encontra na posição indicada." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tvende ce"<<endl;

    return output.str();
}
