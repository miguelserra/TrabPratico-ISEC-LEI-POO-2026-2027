//
// Created by miguel on 29/11/2026.
//

#include "MinerioFerro.h"

#include "PlacaFerro.h"

MinerioFerro::MinerioFerro() : Item(simbolo_item, valor) {}

Item* MinerioFerro::transforma() { return new PlacaFerro; }
