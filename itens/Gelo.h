//
// Created by miguel on 29/11/2026.
//

#ifndef GELO_H
#define GELO_H

#include "Item.h"
#include "../Settings.h"

class Gelo : public Item{
public:
    Gelo();
    Gelo( const Gelo& outro );
    Gelo& operator=( const Gelo& outro );

    Item* clone() const override;
    Item* transforma() override;

private:
    static const char simbolo_item = 'g';
    static const int valor = Settings::valor_gelo;
};


#endif //GELO_H
