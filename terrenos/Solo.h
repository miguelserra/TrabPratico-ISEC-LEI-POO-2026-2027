//
// Created by miguel on 28/11/2026.
//

#ifndef SOLO_H
#define SOLO_H

#include "Terreno.h"


class Solo : public Terreno{

public:
    Solo();

    Item *extracaoMatPrima() override;
    Terreno* transforma() override;

private:
    static const char simbolo = ' ';
    inline static const string tipo = "Solo";
    static const bool aceita_maquinas = true;
};


#endif //SOLO_H
