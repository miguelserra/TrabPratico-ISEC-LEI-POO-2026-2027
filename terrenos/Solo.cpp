//
// Created by miguel on 28/11/2026.
//

#include "Solo.h"


Solo::Solo() : Terreno( simbolo, tipo, aceita_maquinas ) {}


Solo::Solo( const Solo& outro ) : Terreno( outro ) {}


Solo& Solo::operator=( const Solo& outro ) {
    Terreno::operator=( outro );
    return *this;
}


Terreno* Solo::clone() const {
    return new Solo( *this );
}


Item* Solo::extracaoMatPrima() { return nullptr; }
