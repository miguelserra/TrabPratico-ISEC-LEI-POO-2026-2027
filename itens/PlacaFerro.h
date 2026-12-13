//
// Created by miguel on 29/11/2026.
//

#ifndef PLACAFERRO_H
#define PLACAFERRO_H

#include "Item.h"
#include "../Settings.h"

class PlacaFerro : public Item{
public:
    PlacaFerro();
    PlacaFerro( const PlacaFerro& outro );
    PlacaFerro& operator=( const PlacaFerro& outro );

    Item* clone() const override;
    Item* transforma() override;

private:
    static const char simbolo_item = 'p';
    static const int valor = Settings::valor_placa_ferro;
};


#endif //PLACAFERRO_H
