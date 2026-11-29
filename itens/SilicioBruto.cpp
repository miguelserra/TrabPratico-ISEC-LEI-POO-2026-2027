//
// Created by miguel on 29/11/2026.
//

#include "SilicioBruto.h"

#include "SilicioPuro.h"

SilicioBruto::SilicioBruto() : Item(simbolo_item, valor) {}

Item* SilicioBruto::transforma() { return new SilicioPuro; }