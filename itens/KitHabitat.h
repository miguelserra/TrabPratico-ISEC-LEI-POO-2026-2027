//
// Created by miguel on 29/11/2026.
//

#ifndef KITHABITAT_H
#define KITHABITAT_H

#include "Item.h"
#include "../Settings.h"

class KitHabitat : public Item{
public:
    KitHabitat();
    KitHabitat( const KitHabitat& outro );
    KitHabitat& operator=( const KitHabitat& outro );

    Item* clone() const override;
    Item* transforma() override;

private:
    static const char simbolo_item = 'k';
    static const int valor = Settings::valor_kit_habitat;
};


#endif //KITHABITAT_H
