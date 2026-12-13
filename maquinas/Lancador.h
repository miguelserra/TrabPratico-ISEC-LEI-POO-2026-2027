//
// Created by miguel on 22/11/2026.
//

#ifndef LANCADOR_H
#define LANCADOR_H

#include "Maquina.h"
#include "../Settings.h"

class Lancador : public Maquina{
public:
    Lancador( int linha, int coluna, char direcao );
    Lancador( const Lancador& outro );
    Lancador& operator=( const Lancador& outro );

    Maquina* clone() const override;

    string opera( Fabrica& fabrica_ref ) override;
    bool estaProntaParaTratarItem() override;

private:
    static const char simbolo = 'L';
    static const int custo = Settings::lancador_custo;
    static const int custo_melhoria = Settings::lancador_melhoria_custo;
    static const int efeito_melhoria = Settings::lancador_melhoria_reducao_prob;
    static const int max_melhorias = -1;
    static const int prob_perda = Settings::lancador_prob_perda;
    static const int capacidade = 1;
    static const int periodo = Settings::lancador_recarga;
    inline static const string itens_que_aceita = "fsgpiak";
    inline static const string itens_que_envia = "";
};

#endif //LANCADOR_H
