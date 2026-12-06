//
// Created by miguel on 05/12/2026.
//

#include "CmdDespede.h"
#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"

Comando::OutputComando CmdDespede::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    int id_eng;

    iss_args >> ws; //elimina espacos em branco no inico
    iss_args >> id_eng;
    if (!iss_args) {
        escreveOutput(false,"[FALHOU] <id> deve ser um numero inteiro");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    string mensagem;
    string ofertaIA[5] = {"Claude Fable 5.2",
                            "ChatGPT-6.2 Astra",
                            "Gemini 4 Neon",
                            "SpaceX Grok 4.7",
                            "Homem da Situacao Dramatica"};

    int idx = Random::getRandom(4);


    auto[linha, coluna] = pfab->substituiPorIA(id_eng);

    if (linha == -2) {
        mensagem = "[FALHOU] ID indicado nao corresponde ao de nenhum engenheiro da fabrica";
        escreveOutput(false, mensagem);
    }else if (linha == -1) {
        mensagem = "[SUCESSO] Engenheiro com ID=" + to_string(id_eng)
                 + " estava livre e foi prontamente despedido, sendo substituido com sucesso pelo modelo de superinteligencia "
                 + ofertaIA[idx];
        escreveOutput(true, mensagem);
    }else {
        string coordABC = Tradutor::traduzCood2ABC(linha,coluna);
        mensagem = "[SUCESSO] Engenheiro com ID=" + to_string(id_eng) + " estava destacado na maquina na posicao "
                 + coordABC + " e foi prontamente despedido, sendo substituido com sucesso pelo modelo de superinteligencia "
                 + ofertaIA[idx];
        escreveOutput(true, mensagem);
    }

    return obtemOutput();
}

string CmdDespede::ajuda(bool ajuda_completa) const {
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
