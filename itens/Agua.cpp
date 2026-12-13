//
// Created by miguel on 29/11/2026.
//

#include "Agua.h"

Agua::Agua() : Item( simbolo_item, valor ) {}

Agua::Agua( const Agua& outro ) : Item( outro ) {}

Agua& Agua::operator=( const Agua& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* Agua::clone() const {
    return new Agua( *this );
}

Item* Agua::transforma() { return nullptr; }
