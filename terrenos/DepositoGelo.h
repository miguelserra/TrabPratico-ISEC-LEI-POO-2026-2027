//
// Created by miguel on 28/11/2026.
//

#ifndef DEPOSITOGELO_H
#define DEPOSITOGELO_H

#include "Terreno.h"
#include "../Settings.h"

#include "../auxiliares/Random.h"

class DepositoGelo : public Terreno{
public:
    DepositoGelo();
    DepositoGelo( const DepositoGelo& outro );
    DepositoGelo& operator=( const DepositoGelo& outro );
    ~DepositoGelo() override = default;

    Terreno* clone() const override;

    Item* extracaoMatPrima() override;
    Terreno* transformar() override;

private:
    inline static const string designacao = "Deposito H2O";
    static const char simbolo = '~';
    static const bool aceita_maquinas = true;
    static const int qtd_MIN_mat_prima = Settings::deposito_quantidade_min;
    static const int qtd_MAX_mat_prima = Settings::deposito_quantidade_max;
};


#endif //DEPOSITOGELO_H
