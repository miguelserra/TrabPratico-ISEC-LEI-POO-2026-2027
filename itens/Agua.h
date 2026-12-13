//
// Created by miguel on 29/11/2026.
//

#ifndef AGUA_H
#define AGUA_H

#include "Item.h"
#include "../Settings.h"

class Agua : public Item{
public:
    Agua();
    Agua( const Agua& outro );
    Agua& operator=( const Agua& outro );

    Item* clone() const override;

    Item* transforma() override;

private:
    static const char simbolo_item = 'a';
    static const int valor = Settings::valor_agua;
};
#endif //AGUA_H
