//
// Created by miguel on 30/11/2026.
//

#ifndef DEPOSITOFERRO_H
#define DEPOSITOFERRO_H


#include "Terreno.h"
#include "../Settings.h"
#include "../auxiliares/Random.h"

class DepositoFerro : public Terreno{
public:
    DepositoFerro();
    DepositoFerro( const DepositoFerro& outro );
    DepositoFerro& operator=( const DepositoFerro& outro );
    ~DepositoFerro() override = default;

    Terreno* clone() const override;

    Item* extracaoMatPrima() override;
    Terreno* transformar() override;

private:
    inline static const string designacao = "Deposito Fe";
    static const char simbolo = '%';
    static const bool aceita_maquinas = true;
    static const int qtd_MIN_mat_prima = Settings::deposito_quantidade_min;
    static const int qtd_MAX_mat_prima = Settings::deposito_quantidade_max;
};


#endif //DEPOSITOFERRO_H
