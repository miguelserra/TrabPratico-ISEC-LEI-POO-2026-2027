//
// Created by miguel on 22/11/2026.
//

#include "Refinaria.h"
#include "../auxiliares/Tradutor.h"

Refinaria::Refinaria(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria
        , prob_perda, periodo, capacidade, itens_que_aceita, itens_que_envia) {}

string Refinaria::opera(Fabrica &fabrica_ref) {

    //efeito de melhoria dos engenheiros
    int novo_periodo = Refinaria::periodo - Maquina::obtemNumEngenheiros();
    definePeriodoOperacao(novo_periodo < 1 ? 1 : novo_periodo);

    ///////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    output << Maquina::perdeItem();
    output << Maquina::transfereItem(fabrica_ref);

    //PROCESSO DE TRANSFORMACAO ----------------------------------------------------------------------------------------
    //verifica se esta em condiçoes de transformar materia prima
    if (!Refinaria::estaProntaParaTratarItem()) { return output.str(); } //metodo reduz o tempo em 1 unidade na maquina

    string coordABC = Maquina::obtemPosicaoABC();

    //procura transformar item
    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem == nullptr ) {
        return output.str();
    }

    Item* pitem_transformado = pitem->transforma();
    if (pitem_transformado != nullptr) {
        Maquina::trocaItem(pitem_transformado);
        output << "Refinaria na posicao " << coordABC << ": produziu " << pitem_transformado->obtemDesignacao() << endl;
    }

    return output.str();
}

bool Refinaria::estaProntaParaTratarItem() {
    if ( !Maquina::estaProntaParaTratarItem() )   { return false; }
    if ( Maquina::obtemNumItensTotal() == 0)      { return false; }

    return true;
}
