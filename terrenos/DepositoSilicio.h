//
// Created by miguel on 30/11/2026.
//

#ifndef DEPOSITOSILICIO_H
#define DEPOSITOSILICIO_H

#include "Terreno.h"
#include "../Settings.h"
#include "../auxiliares/Random.h"

class DepositoSilicio : public Terreno{
public:
    DepositoSilicio();
    DepositoSilicio( const DepositoSilicio& outro );
    DepositoSilicio& operator=( const DepositoSilicio& outro );
    ~DepositoSilicio() override = default;

    Terreno* clone() const override;

    Item* extracaoMatPrima() override;
    Terreno* transformar() override;

private:
    inline static const string designacao = "Deposito Si";
    static const char simbolo = '$';
    static const bool aceita_maquinas = true;
    static const int qtd_MIN_mat_prima = Settings::deposito_quantidade_min;
    static const int qtd_MAX_mat_prima = Settings::deposito_quantidade_max;
};


#endif //DEPOSITOSILICIO_H
