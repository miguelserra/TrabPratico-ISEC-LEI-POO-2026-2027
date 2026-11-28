//
// Created by miguel on 28/11/2026.
//

#include "Deposito.h"


Deposito::Deposito(char simbolo)
    : Terreno(simbolo, simbolo2tipo.at(simbolo), aceita_maquinas) {

    decrementaQtdMateriaPrima(-1 * Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima));

}

