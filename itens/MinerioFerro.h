//
// Created by miguel on 29/11/2026.
//

#ifndef MINERIOFERRO_H
#define MINERIOFERRO_H

#include "Item.h"
#include "../Settings.h"

class MinerioFerro : public Item{
public:
    MinerioFerro();
    MinerioFerro( const MinerioFerro& outro );
    MinerioFerro& operator=( const MinerioFerro& outro );

    Item* clone() const override;
    Item* transforma() override;

private:
    static const char simbolo_item = 'f';
    static const int valor = Settings::valor_minerio_ferro;
};


#endif //MINERIOFERRO_H
