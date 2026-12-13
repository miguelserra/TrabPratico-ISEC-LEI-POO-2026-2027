//
// Created by miguel on 29/11/2026.
//

#include "KitHabitat.h"

KitHabitat::KitHabitat() : Item( simbolo_item, valor ) {}

KitHabitat::KitHabitat( const KitHabitat& outro ) : Item( outro ) {}

KitHabitat& KitHabitat::operator=( const KitHabitat& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* KitHabitat::clone() const {
    return new KitHabitat( *this );
}

Item* KitHabitat::transforma() { return nullptr; }
