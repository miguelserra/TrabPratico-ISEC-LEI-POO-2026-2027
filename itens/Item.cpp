//
// Created by miguel on 21/11/2026.
//

#include "Item.h"
#include "../auxiliares/Tradutor.h"


Item::Item(char simbolo, int valor) : simbolo(simbolo), designacao(Tradutor::traduzSimboloItem(simbolo)), valor(valor){}

char Item::obtemSimbolo() const         { return simbolo; }
string Item::obtemDesignacao() const    { return designacao; }
