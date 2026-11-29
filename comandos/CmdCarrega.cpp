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
        delete(pfabrica_ref); //garantir que o destrutor é chamado
        pfabrica_ref = nullptr;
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