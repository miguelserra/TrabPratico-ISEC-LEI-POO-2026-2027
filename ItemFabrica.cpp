//
// Created by miguel on 18/10/2026.
//

#include "ItemFabrica.h"
#include <string>
#include "Settings.h"

ItemFabrica::ItemFabrica(char tipo_item){
    defineTipo(tipo_item);
}

void ItemFabrica::defineTipo(char tipo_item) {

    this->tipo_item = tipo_item;

    switch (tipo_item) {
        case 'f':
            valor = Settings::valor_minerio_ferro;
            break;
        case 's':
            valor = Settings::valor_silicio_puro;
            break;
        case 'g':
            valor = Settings::valor_gelo;
            break;
        case 'p':
            valor = Settings::valor_placa_ferro;
            break;
        case 'i':
            valor = Settings::valor_silicio_puro;
            break;
        case 'a':
            valor = Settings::valor_agua;
            break;
        case 'k':
            valor = Settings::valor_kit_habitat;
            break;
        default:
            throw "ErrTypeUndef" ;
    }
}

int ItemFabrica::obtemValor() const {
    return valor;
}
