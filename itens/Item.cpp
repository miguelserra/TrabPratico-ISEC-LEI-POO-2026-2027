//
// Created by miguel on 21/11/2026.
//

#include "Item.h"

static string traduzDesignacao(const char simbolo ) {
    if (simbolo == 'f') { return "Minerio de ferro"; }
    if (simbolo == 's') { return "Silicio bruto"; }
    if (simbolo == 'g') { return "Gelo"; }
    if (simbolo == 'p') { return "Placa de Ferro"; }
    if (simbolo == 'i') { return "Silicio puro"; }
    if (simbolo == 'a') { return "Agua"; }
    if (simbolo == 'k') { return "Kit de Habitat"; }
    return "<ITEM DESCONHECIDO>";
}

Item::Item(char simbolo) : simbolo(simbolo), designacao(traduzDesignacao(simbolo)){}

char Item::obtemSimbolo() const {
    return simbolo;
}

string Item::obtemDesignacao() const {
    return designacao;
}
