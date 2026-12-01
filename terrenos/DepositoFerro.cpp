//
// Created by miguel on 30/11/2026.
//

#include "DepositoFerro.h"

#include "../itens/MinerioFerro.h"

DepositoFerro::DepositoFerro()
    : Terreno(  simbolo, designacao, aceita_maquinas,
                Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima)) {}

Item* DepositoFerro::extracaoMatPrima() {
    Item* pitem = new MinerioFerro;
    decrementaQtdMateriaPrima();
    return pitem;
}

bool DepositoFerro::estaEsgotado() const {
    return (obtemQuantidadeMateriaPrima() == 0) ;
}
