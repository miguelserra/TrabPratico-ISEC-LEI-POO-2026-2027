//
// Created by miguel on 29/11/2026.
//

#include "SilicioPuro.h"

SilicioPuro::SilicioPuro() : Item( simbolo_item, valor ) {}

SilicioPuro::SilicioPuro( const SilicioPuro& outro ) : Item( outro ) {}

SilicioPuro& SilicioPuro::operator=( const SilicioPuro& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* SilicioPuro::clone() const {
    return new SilicioPuro( *this );
}

Item* SilicioPuro::transforma() { return nullptr; }
