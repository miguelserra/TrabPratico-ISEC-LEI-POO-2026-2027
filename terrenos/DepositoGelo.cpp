//
// Created by miguel on 28/11/2026.
//

#include "DepositoGelo.h"

#include "Solo.h"
#include "../itens/Gelo.h"


DepositoGelo::DepositoGelo()
    : Terreno(  simbolo, designacao, aceita_maquinas,
                Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima)) {}

Item* DepositoGelo::extracaoMatPrima() {
    Item* pitem = new Gelo;
    decrementaQtdMateriaPrima();
    return pitem;
}

Terreno *DepositoGelo::transformar() {
    if (obtemQuantidadeMateriaPrima() != 0) {
        return nullptr;
    }
    return new Solo;
}
