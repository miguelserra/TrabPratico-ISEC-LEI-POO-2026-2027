//
// Created by miguel on 28/11/2026.
//

#ifndef SOLO_H
#define SOLO_H

#include "Terreno.h"
#include "../Settings.h"
#include "../auxiliares/Random.h"

class Solo : public Terreno{

public:
    Solo();

    //string opera() override;

private:
    static const char simbolo = ' ';
    inline static const string tipo = "Solo";
    static const int max_qtd_materia_prima = 0;//Settings::deposito_quantidade_min;
    static const int min_qtd_materia_prima = 0;//Settings::deposito_quantidade_max;
};


#endif //SOLO_H
