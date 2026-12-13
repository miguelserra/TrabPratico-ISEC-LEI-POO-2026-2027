//
// Created by miguel on 29/11/2026.
//

#include "Gelo.h"

#include "Agua.h"

Gelo::Gelo() : Item( simbolo_item, valor ) {}

Gelo::Gelo( const Gelo& outro ) : Item( outro ) {}

Gelo& Gelo::operator=( const Gelo& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* Gelo::clone() const {
    return new Gelo(*this);
}

Item* Gelo::transforma() { return new Agua; }
