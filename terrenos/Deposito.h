//
// Created by miguel on 28/11/2026.
//

#ifndef DEPOSITO_H
#define DEPOSITO_H

#include "Terreno.h"
#include "../Settings.h"
#include "../auxiliares/Random.h"
#include <map>

class Deposito : public Terreno{

public:
    Deposito(char simbolo);
    Item *extracaoMatPrima() override;
    Terreno* transforma() override;

private:
    static const bool aceita_maquinas = true;
    static const int qtd_MIN_materia_prima = Settings::deposito_quantidade_min;
    static const int qtd_MAX_materia_prima = Settings::deposito_quantidade_max;
    inline static const map<char, string> simbolo2tipo {
                                                        {'%', "Deposito Fe"},
                                                        {'$' ,"Deposito Si"},
                                                        {'~', "Deposito H2O"}
                                                        };
};


#endif //DEPOSITO_H
