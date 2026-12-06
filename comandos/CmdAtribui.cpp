//
// Created by miguel on 05/12/2026.
//

#include "CmdAtribui.h"
#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"

Comando::OutputComando CmdAtribui::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();;

    //VALIDACA0 FAB ///////////////////////////////////////////////////////////////////////////////////////////

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    //VALIDACA0 ARGS ////////////////////////////////////////////////////////////////////////////////////////

    istringstream iss_args(argumentos);
    int id_eng;

    iss_args >> id_eng;
    if (!iss_args) {
        Comando::escreveOutput(false,"[FALHOU] <id> deve ser um numero inteiro");
        return obtemOutput();
    }

    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] = coord_out_byref;

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    string mensagem;
    int res = pfab->atribuiEngenheiro(id_eng, linha, coluna);

    if (res != 0) {
        if (res == 1) { mensagem = "[FALHOU] ID indicado nao corresponde ao de nenhum engenheiro da fabrica"; }
        if (res == 2) { mensagem = "[FALHOU] Posicao indicada nao tem maquina instalada"; }
        escreveOutput(false, mensagem);
    }else {
        mensagem = "[SUCESSO] Engenheiro com ID=" + to_string(id_eng)
                 + " atribuido a maquina em " + Tradutor::traduzCood2ABC(linha, coluna);
        escreveOutput(true, mensagem);
    }

    return obtemOutput();
}

string CmdAtribui::ajuda(bool ajuda_completa) const {
    string ajuda_base = "despede <id>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'despede' - Envia o engenheiro indicado em férias permanentes para a Terra." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<id> - id do engenheiro (valor inteiro)" << endl;
    output << "\texemplo: " << endl;
    output << "\t\tdespede 2"<<endl;

    return output.str();
}
