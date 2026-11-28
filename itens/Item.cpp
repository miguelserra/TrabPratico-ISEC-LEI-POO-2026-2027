//
// Created by miguel on 21/11/2026.
//

#include "Item.h"
#include "../auxiliares/Tradutor.h"


Item::Item(char simbolo) : simbolo(simbolo), designacao(Tradutor::traduzSimboloItem(simbolo)){}

char Item::obtemSimbolo() const {
    return simbolo;
}

string Item::obtemDesignacao() const {
    return designacao;
}
