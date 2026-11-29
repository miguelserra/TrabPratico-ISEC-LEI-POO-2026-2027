//
// Created by miguel on 15/11/2026.
//

#include "CmdFabrica.h"

#include <sstream>

Comando::OutputComando CmdFabrica::executa(Fabrica*& pfabrica_ref, const string& argumentos) {

    if (pfabrica_ref != nullptr) {
        escreveOutput(false,"[FALHOU] Ja existe uma fabrica associada ao simulador");
        return obtemOutput();
    }

    int num_linhas, num_colunas;
    istringstream iss_args(argumentos);
    if (!(iss_args >> num_linhas) || !(iss_args >> num_colunas)) {
        escreveOutput(false,"[FALHOU] Numero de linhas e colunas devem ser valores inteiros entre 1 e 26");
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
        pfabrica_ref = new Fabrica(num_linhas, num_colunas);
        escreveOutput(true,"[SUCESSO] Fabrica criada!");
    } catch (invalid_argument& erro) {
        delete(pfabrica_ref); //garantir que o destrutor é chamado
        pfabrica_ref = nullptr;
        escreveOutput(false, erro.what());
    }

    return obtemOutput();
}

string CmdFabrica::ajuda(bool ajuda_completa) const {

    string ajuda_base = "fabrica <nl> <nc>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'fabrica' - Cria a fábrica com o número de linhas e de colunas indicado (máximo 26 cada)." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nl> - numero de linhas (inteiro > 0)"<<endl;
    output << "\t\t<nc> - numero de colunas (inteiro > 0)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tfabrica 12 20"<<endl;

    return output.str();
}

