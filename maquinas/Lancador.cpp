//
// Created by miguel on 22/11/2026.
//

#include "Lancador.h"

Lancador::Lancador(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Lancador::opera(Fabrica &fabrica_ref) {


    ostringstream output;
    output << Maquina::opera(fabrica_ref);
    string coordABC = Maquina::obtemPosicaoABC();

    //PROCESSO DE PRODUÇAO  -------------------------------------------------------------------------------------------
    if (!Maquina::estaProntaParaTratarItem()) { return output.str(); } //metodo reduz o tempo em 1 unidade na maquina

    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem == nullptr ) {
        return output.str();
    }

    string designacao_item = pitem->obtemDesignacao();
    int creditos_coletados = 1100000; //criar funcao do item
    delete pitem;

    //

    output << "Lancador na posicao " << coordABC << ": enviou " << designacao_item << "para a Terra" << endl;
    return output.str();


}