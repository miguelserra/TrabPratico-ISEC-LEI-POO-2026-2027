//
// Created by miguel on 29/11/2026.
//

#include "SilicioBruto.h"

#include "SilicioPuro.h"

SilicioBruto::SilicioBruto() : Item( simbolo_item, valor ) {}

SilicioBruto::SilicioBruto( const SilicioBruto& outro ) : Item( outro ) {}

SilicioBruto& SilicioBruto::operator=( const SilicioBruto& outro ) {
    Item::operator=( outro );
    return *this;
}

Item* SilicioBruto::clone() const {
    return new SilicioBruto( *this );
}

Item* SilicioBruto::transforma() { return new SilicioPuro; }
