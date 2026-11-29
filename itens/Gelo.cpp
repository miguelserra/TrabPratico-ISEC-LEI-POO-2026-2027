//
// Created by miguel on 29/11/2026.
//

#include "Gelo.h"

#include "Agua.h"

Gelo::Gelo() : Item(simbolo_item, valor) {}

Item* Gelo::transforma() { return new Agua; }