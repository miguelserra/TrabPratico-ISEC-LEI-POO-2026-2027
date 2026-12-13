//
// Created by miguel on 30/11/2026.
//

#include "DepositoFerro.h"

#include "Solo.h"
#include "../itens/MinerioFerro.h"

DepositoFerro::DepositoFerro()
    : Terreno( simbolo, designacao, aceita_maquinas, Random::getRandom( qtd_MIN_mat_prima, qtd_MAX_mat_prima ) ) {}


DepositoFerro::DepositoFerro( const DepositoFerro& outro ) : Terreno( outro ) {}


DepositoFerro& DepositoFerro::operator=( const DepositoFerro& outro ) {
    Terreno::operator=( outro );
    return *this;
}


Terreno* DepositoFerro::clone() const {
    return new DepositoFerro( *this );
}


Item* DepositoFerro::extracaoMatPrima() {
    Item* pitem = new MinerioFerro;
    decrementaQtdMateriaPrima();
    return pitem;
}

Terreno* DepositoFerro::transformar() {
    if ( obtemQuantidadeMateriaPrima() != 0 ) {
        return nullptr;
    }
    return new Solo;
}
