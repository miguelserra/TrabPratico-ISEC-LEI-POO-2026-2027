//
// Created by miguel on 22/11/2026.
//

#include "Refinaria.h"
#include "../auxiliares/Tradutor.h"

Refinaria::Refinaria(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Refinaria::opera(Fabrica &fabrica_ref) {

    ostringstream output;
    output << Maquina::opera(fabrica_ref);

    //PROCESSO DE TRANSFORMACAO ----------------------------------------------------------------------------------------
    //verifica se esta em condiçoes de transformar materia prima
    if (!Refinaria::estaProntaParaProduzirItem()) { return output.str(); } //metodo reduz o tempo em 1 unidade na maquina

    auto [pos_linha, pos_coluna] = Maquina::obtemCoordPosFabrica();
    string coordABC = Tradutor::traduzCood2ABC(pos_linha,pos_coluna);

    //procura transformar item
    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem == nullptr ) { return output.str(); }

    //guardar item na lista
    Item* pitem_transformado = pitem->transforma();
    Maquina::trocaItem(pitem_transformado);
    output << "Refinaria na posicao " << coordABC << ": produziu " << pitem->obtemDesignacao() << endl;
    return output.str();
}

bool Refinaria::estaProntaParaProduzirItem() {
    if ( !Maquina::estaProntaParaProduzirItem() )   { return false; }
    if ( Maquina::obtemNumItensTotal() == 0)             { return false; }

    return true;
}