//
// Created by miguel on 28/11/2026.
//

#ifndef CRATERA_H
#define CRATERA_H


#include "Terreno.h"

class Cratera : public Terreno{

public:
    Cratera();
    Cratera( const Cratera& outro );
    Cratera& operator=( const Cratera& outro );
    ~Cratera() override = default;

    Terreno* clone() const override;

    Item *extracaoMatPrima() override;

private:
    static const char simbolo = '#';
    inline static const string tipo = "Cratera";
    static const bool aceita_maquinas = false;
};

#endif //CRATERA_H
