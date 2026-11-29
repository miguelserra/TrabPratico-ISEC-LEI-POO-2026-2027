//
// Created by miguel on 28/11/2026.
//

#include "Deposito.h"

#include "../itens/Gelo.h"
#include "../itens/MinerioFerro.h"
#include "../itens/SilicioBruto.h"


Deposito::Deposito(char simbolo)
    : Terreno(  simbolo, simbolo2tipo.at(simbolo), aceita_maquinas,
                Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima)) {}

Item* Deposito::extracaoMatPrima() {

    void decrementaQtdMateriaPrima();

    switch( obtemSimboloTerreno() ) {
        case '%':
            return new MinerioFerro;
        case '$':
            return new SilicioBruto;
        case '~':
            return new Gelo;
        default :
            return nullptr;
    }

}

Terreno* Deposito::transforma() {

    Terreno* tmp = new Solo()

    return ;
}
