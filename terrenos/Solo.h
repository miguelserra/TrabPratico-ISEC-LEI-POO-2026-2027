//
// Created by miguel on 28/11/2026.
//

#ifndef SOLO_H
#define SOLO_H

#include "Terreno.h"


class Solo : public Terreno{
public:
    Solo();
    Solo( const Solo& outro );
    Solo& operator=( const Solo& outro );
    ~Solo() override = default;

    Terreno* clone() const override;

    Item* extracaoMatPrima() override;

private:
    static const char simbolo = ' ';
    inline static const string tipo = "Solo";
    static const bool aceita_maquinas = true;
};


#endif //SOLO_H
