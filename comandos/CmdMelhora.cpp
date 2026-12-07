//
// Created by miguel on 06/12/2026.
//

#include "CmdMelhora.h"

#include "CmdFabrica.h"
#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"


Comando::OutputComando CmdMelhora::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    // VALIDACA0 FAB ///////////////////////////////////////////////////////////////////////////////////////////

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    // VALIDACA0 ARGS ////////////////////////////////////////////////////////////////////////////////////////

    istringstream iss_args(argumentos);

    //tenho que extrair o tipo_maq primeiro para passar o istreamstring ao metodo da classe Comando
    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] = coord_out_byref;

    if (linha == -1) {
        escreveOutput(false,msg_falha_pos_fabrica_invalida);
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    string mensagem;
    string comentario_do_tesoureiro[3] = {
        "Vamos la ver se vale a pena...",
        "Ficou como nova!!",
        "A gastar a este ritmo, vamos ter de despedir pessoal..."
    };
    int idx = Random::getRandom(2);

    Maquina* pmaq = pfab->obtemPosicao(linha, coluna).obtemPtrMaquina();
    if (pmaq == nullptr){
        escreveOutput(false,"[FALHOU] Nao existe maquina na posicao indicada");
        return obtemOutput();
    }

    int custo = pmaq->obtemCustoMelhoria();
    if ( custo > pfab->obtemNumCreditos()) {
         mensagem = "[FALHOU] A Fabrica nao tem dinheiro para estas coisas, portanto a Maquina "
                    + pmaq->obtemDesignacao() + " vai ter de ficar assim como esta'";
        escreveOutput(false, mensagem);
        return obtemOutput();
    }

    if (!pmaq->aplicaMelhoria()) {
        mensagem = "[FALHOU] A Maquina " + pmaq->obtemDesignacao() + " ja nao pode ser mais melhorada";
        escreveOutput(false, mensagem);
        return obtemOutput();
    }

    pfab->adicionaCreditos(-custo);
    mensagem = "[SUCESSO] A Fabrica investiu " + to_string(custo) + " creditos na Maquina " + pmaq->obtemDesignacao() + ". "
                + comentario_do_tesoureiro[idx];
    escreveOutput(true, mensagem);
    return obtemOutput();

}

string CmdMelhora::ajuda(bool ajuda_completa) const {
    string ajuda_base = "melhora <lc>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'melhora' - Melhora a máquina que se encontra na posição indicada, ";
    output <<                                       "de acordo com a natureza da máquina e pagando o respetivo custo." << endl;
    output << "\tutilizacao:" << endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna" << endl;
    output << "\texemplo: " << endl;
    output << "\t\tmelhora hi"<<endl;

    return output.str();
}