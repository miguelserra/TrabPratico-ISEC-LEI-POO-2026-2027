//
// Created by miguel on 29/11/2026.
//

#include "PlacaFerro.h"

PlacaFerro::PlacaFerro() : Item( simbolo_item, valor ) {}

PlacaFerro::PlacaFerro( const PlacaFerro& outro ) : Item( outro ) {}

PlacaFerro& PlacaFerro::operator=( const PlacaFerro& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* PlacaFerro::clone() const {
    return new PlacaFerro( *this );
}


Item* PlacaFerro::transforma() { return nullptr; }
