//
// Created by miguel on 15/11/2026.
//

#include <sstream>
#include "CmdCompra.h"
#include "CmdFabrica.h"
#include "../auxiliares/Tradutor.h"


Comando::OutputComando CmdCompra::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    // VALIDACA0 FAB ///////////////////////////////////////////////////////////////////////////////////////////

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    // VALIDACA0 ARGS ////////////////////////////////////////////////////////////////////////////////////////

    istringstream iss_args(argumentos);
    string tipo_maq;
    string dir;

    //tenho que extrair o tipo_maq primeiro para passar o istreamstring ao metodo da classe Comando
    iss_args >> tipo_maq;
    if (tipo_maq.length()>1) {
        escreveOutput(false,"[FALHOU] Tipo de maquina desconhecido");
        return obtemOutput();
    }

    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] = coord_out_byref;

    if (linha == -1) {
        escreveOutput(false,msg_falha_pos_fabrica_invalida);
        return obtemOutput();
    }

    if (!pfab->obtemPosicao(linha,coluna).obtemPtrTerreno()->aceitaMaquinas()) {
        escreveOutput(false,"[FALHOU] Posicao escolhida tem uma Cratera");
        return obtemOutput();
    }

    iss_args >> dir;
    //usei string para contemplar input multi caracter (que acaba a dar em erro e rejeita comando)
    if (dir != "c" && dir != "b" && dir != "e" && dir != "d") {
        escreveOutput(false,"[FALHOU] Direcao de saida invalida");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    //usei string para contemplar input multi caracter
    Maquina* pmaquina = Maquina::criaMaquinaNaFabrica(tipo_maq[0], linha, coluna, dir[0]);
    if (pmaquina == nullptr){
        escreveOutput(false,"[FALHOU] Tipo de maquina desconhecido");
        return obtemOutput();
    }

    int res = pfab->compraMaquina(pmaquina);
    if (res != 0) {
        if (res == 1) { escreveOutput(false,"[FALHOU] Saldo insuficiente para adquirir maquina"); }
        if (res == 2) { escreveOutput(false,"[FALHOU] Ja existe uma Maquina na posicao indicada"); }
        delete pmaquina;
        return obtemOutput();
    }

    string mensagem = "[SUCESSO] Maquina do tipo " + pmaquina->obtemDesignacao() + " comprada para a posicao "
                    + Tradutor::traduzCood2ABC(linha,coluna)
                    + " com direcao de saida para " + Tradutor::traduzCharDirecao(dir[0]);

    escreveOutput(true,mensagem);
    return obtemOutput();
}

string CmdCompra::ajuda(bool ajuda_completa) const {
    string ajuda_base = "compra <tipo> <lc> <dir>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'compra' - Compra uma máquina do tipo indicado e coloca-a na posição lc com a direção de saída dir." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<tipo> - caracteres do tipo de maquina p (perfuradora), t (transportador), r (refinaria), o (oficina), s (silo), l (lançador)" <<endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\t\t<dir> - caracter da direcao de saida (c,b,e,d)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tcompra t ce d"<<endl;

    return output.str();
}