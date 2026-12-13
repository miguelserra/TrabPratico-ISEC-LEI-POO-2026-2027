//
// Created by miguel on 29/11/2026.
//

#include "MinerioFerro.h"

#include "PlacaFerro.h"

MinerioFerro::MinerioFerro() : Item( simbolo_item, valor ) {}

MinerioFerro::MinerioFerro( const MinerioFerro& outro ) : Item( outro ) {}

MinerioFerro& MinerioFerro::operator=( const MinerioFerro& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* MinerioFerro::clone() const {
    return new MinerioFerro( *this );
}


Item* MinerioFerro::transforma() { return new PlacaFerro; }
