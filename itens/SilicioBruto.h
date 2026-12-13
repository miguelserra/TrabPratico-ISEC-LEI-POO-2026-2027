//
// Created by miguel on 29/11/2026.
//

#ifndef SILICIOBRUTO_H
#define SILICIOBRUTO_H

#include "Item.h"
#include "../Settings.h"

class SilicioBruto : public Item{
public:
    SilicioBruto();
    SilicioBruto( const SilicioBruto& outro );
    SilicioBruto& operator=( const SilicioBruto& outro );

    Item* clone() const override;
    Item* transforma() override;

private:
    static const char simbolo_item = 's';
    static const int valor = Settings::valor_silicio_bruto;
};


#endif //SILICIOBRUTO_H
