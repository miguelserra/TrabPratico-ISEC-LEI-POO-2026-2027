//
// Created by miguel on 28/11/2026.
//

#include "Cratera.h"

Cratera::Cratera() : Terreno( simbolo, tipo, aceita_maquinas ) {}

Cratera::Cratera( const Cratera& outro ) : Terreno( outro ) {}

Cratera& Cratera::operator=( const Cratera& outro ) {
    Terreno::operator=( outro );
    return *this;
}

Terreno* Cratera::clone() const {
    return new Cratera( *this );
}


Item* Cratera::extracaoMatPrima() {
    return nullptr;
}
