//
// Created by miguel on 21/11/2026.
//

#ifndef SILO_H
#define SILO_H

#include "Maquina.h"
#include "../Settings.h"

class Silo : public Maquina{
public:
    Silo( int linha, int coluna, char direcao );
    Silo( const Silo& outro );
    Silo& operator=( const Silo& outro );

    Maquina* clone() const override;

    string opera( Fabrica& fabrica_ref ) override;

    bool estaProntaParaTratarItem() override;

private:
    static const char simbolo = 'S';
    static const int custo = Settings::silo_custo;
    static const int custo_melhoria = Settings::silo_melhoria_custo;
    static const int efeito_melhoria = Settings::silo_melhoria_reducao_prob;
    static const int max_melhorias = -1;
    static const int prob_perda = Settings::silo_prob_perda;
    static const int capacidade = -1;
    static const int periodo = 1;
    inline static const string itens_que_aceita = "fsgpiak";
    inline static const string itens_que_envia = "fsgpiak";
};

#endif //SILO_H
