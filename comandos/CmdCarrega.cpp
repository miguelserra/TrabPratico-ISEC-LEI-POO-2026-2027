//
// Created by miguel on 15/11/2026.
//

#include "CmdCarrega.h"

#include <sstream>

CmdCarrega::CmdCarrega(){}

Comando::OutputComando CmdCarrega::executa(Fabrica *&pfab_ref, const string &argumentos) {

    if (!verificaFabricaCriada(pfab_ref)) { return obtemOutput(); }

    string nome_ficheiro;
    istringstream iss_args(argumentos);
    if (!(iss_args >> nome_ficheiro)) {
        escreveOutput(false,"[FALHOU] Erro ao tentar ler o nome do ficheiro do mapa de fabrica");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    try {
        pfab_ref = new Fabrica(nome_ficheiro);
        escreveOutput(true,msg_sucesso_fabrica_criada);
    } catch (invalid_argument& erro) {
        delete(pfab_ref); //garantir que o destrutor é chamado
        pfab_ref = nullptr;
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