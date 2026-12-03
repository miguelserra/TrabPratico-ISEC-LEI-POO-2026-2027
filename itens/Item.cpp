//
// Created by miguel on 21/11/2026.
//

#include "Item.h"
#include "../auxiliares/Tradutor.h"


Item::Item(char simbolo, int valor)
    : simbolo(simbolo), designacao(Tradutor::traduzSimboloItem(simbolo)), valor(valor), instante_ultima_movimentacao(0){}

void Item::guardInstanteUltimaMovimentacao(int instante) {
    instante_ultima_movimentacao = instante;
}

char Item::obtemSimbolo() const         { return simbolo; }
string Item::obtemDesignacao() const    { return designacao; }
int Item::obtemValor() const            { return valor; }

int Item::obtemInstanteUltimaMovimentacao() const   { return instante_ultima_movimentacao; }
