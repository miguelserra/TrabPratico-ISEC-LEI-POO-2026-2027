//
// Created by miguel on 15/11/2026.
//

#include "CmdCarrega.h"

#include <sstream>

CmdCarrega::CmdCarrega(){}

Comando::OutputComando CmdCarrega::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    string nome_ficheiro;
    if (!(iss_args >> nome_ficheiro)) {
        escreveOutput(false,"[FALHOU] Erro ao tentar ler o nome do ficheiro do mapa de fabrica");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    try {
        simulador_ref.criaFabrica( new Fabrica(nome_ficheiro) );
        escreveOutput(true,msg_sucesso_fabrica_criada);
    } catch (invalid_argument& erro) {
        escreveOutput(false, erro.what());
    }

    return obtemOutput();
}



string CmdCarrega::ajuda(bool ajuda_completa) const {
    string ajuda_base = "carrega <nome-do-ficheiro>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'carrega' - Cria a fábrica a partir do mapa descrito no ficheiro indicado." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nome-do-ficheiro> - ficheiro de texto com o mapa das posicoes da fabrica"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tcarrega mapa1.txt"<<endl;

    return output.str();
}