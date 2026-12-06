//
// Created by miguel on 15/11/2026.
//

#include "CmdFabrica.h"

#include <sstream>

Comando::OutputComando CmdFabrica::executa(SimuladorFabrica& simulador_ref, const string& argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (verificaFabricaCriada(pfab)) { return obtemOutput(); }

    int num_linhas, num_colunas;
    istringstream iss_args(argumentos);
    if (!(iss_args >> num_linhas) || !(iss_args >> num_colunas)) {
        escreveOutput(false,"[FALHOU] Numero de linhas e colunas devem ser valores inteiros entre 1 e 26");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    try {
        simulador_ref.criaFabrica( new Fabrica(num_linhas, num_colunas) );
        escreveOutput(true,msg_sucesso_fabrica_criada);
    } catch (invalid_argument& erro) {
        delete(pfab); //garantir que o destrutor é chamado
        pfab = nullptr;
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

