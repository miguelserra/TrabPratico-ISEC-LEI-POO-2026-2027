//
// Created by miguel on 30/11/2026.
//

#include "DepositoSilicio.h"

#include "Solo.h"
#include "../itens/SilicioBruto.h"


DepositoSilicio::DepositoSilicio()
    : Terreno(  simbolo, designacao, aceita_maquinas,
                Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima)) {}


Item* DepositoSilicio::extracaoMatPrima() {
    Item* pitem = new SilicioBruto;
    decrementaQtdMateriaPrima();
    return pitem;
}

Terreno* DepositoSilicio::transformar()  {
    if (obtemQuantidadeMateriaPrima() != 0) {
        return nullptr;
    }
    return new Solo;
}
