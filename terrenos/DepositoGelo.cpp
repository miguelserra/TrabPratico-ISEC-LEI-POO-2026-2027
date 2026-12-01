//
// Created by miguel on 28/11/2026.
//

#include "DepositoGelo.h"

#include "../itens/Gelo.h"


DepositoGelo::DepositoGelo()
    : Terreno(  simbolo, designacao, aceita_maquinas,
                Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima)) {}

Item* DepositoGelo::extracaoMatPrima() {
    Item* pitem = new Gelo;
    decrementaQtdMateriaPrima();
    return pitem;
}

bool DepositoGelo::estaEsgotado() const {
    return (obtemQuantidadeMateriaPrima() == 0) ;
}
