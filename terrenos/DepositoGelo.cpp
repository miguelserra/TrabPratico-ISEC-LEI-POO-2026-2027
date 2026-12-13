//
// Created by miguel on 28/11/2026.
//

#include "DepositoGelo.h"

#include "Solo.h"
#include "../itens/Gelo.h"


DepositoGelo::DepositoGelo()
    : Terreno( simbolo, designacao, aceita_maquinas, Random::getRandom( qtd_MIN_mat_prima, qtd_MAX_mat_prima ) ) {}


DepositoGelo::DepositoGelo( const DepositoGelo& outro ) : Terreno( outro ) {}


DepositoGelo& DepositoGelo::operator=( const DepositoGelo& outro ) {
    Terreno::operator=( outro );
    return *this;
}


Terreno* DepositoGelo::clone() const {
    return new DepositoGelo( *this );
}


Item* DepositoGelo::extracaoMatPrima() {
    Item* pitem = new Gelo;
    decrementaQtdMateriaPrima();
    return pitem;
}

Terreno* DepositoGelo::transformar() {
    if ( obtemQuantidadeMateriaPrima() != 0 ) {
        return nullptr;
    }
    return new Solo;
}
