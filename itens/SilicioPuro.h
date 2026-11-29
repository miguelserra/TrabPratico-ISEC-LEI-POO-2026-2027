//
// Created by miguel on 29/11/2026.
//

#ifndef SILICIOPURO_H
#define SILICIOPURO_H

#include "Item.h"
#include "../Settings.h"


class SilicioPuro : public Item {
public:
    SilicioPuro();
    Item* transforma() override;
private:
    static const char simbolo_item = 'i';
    static const int valor = Settings::valor_silicio_puro;
};


#endif //SILICIOPURO_H
