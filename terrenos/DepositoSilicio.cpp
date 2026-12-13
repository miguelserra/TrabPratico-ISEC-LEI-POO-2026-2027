//
// Created by miguel on 30/11/2026.
//

#include "DepositoSilicio.h"

#include "Solo.h"
#include "../itens/SilicioBruto.h"


DepositoSilicio::DepositoSilicio()
    : Terreno( simbolo, designacao, aceita_maquinas, Random::getRandom( qtd_MIN_mat_prima, qtd_MAX_mat_prima ) ) {}


DepositoSilicio::DepositoSilicio( const DepositoSilicio& outro ) : Terreno( outro ) {}


DepositoSilicio& DepositoSilicio::operator=( const DepositoSilicio& outro ) {
    Terreno::operator=( outro );
    return *this;
}


Terreno* DepositoSilicio::clone() const {
    return new DepositoSilicio( *this );
}


Item* DepositoSilicio::extracaoMatPrima() {
    Item* pitem = new SilicioBruto;
    decrementaQtdMateriaPrima();
    return pitem;
}

Terreno* DepositoSilicio::transformar() {
    if ( obtemQuantidadeMateriaPrima() != 0 ) {
        return nullptr;
    }
    return new Solo;
}
