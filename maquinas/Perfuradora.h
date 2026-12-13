//
// Created by miguel on 22/11/2026.
//

#ifndef PERFURADORA_H
#define PERFURADORA_H

#include "Maquina.h"
#include "../Settings.h"

class Perfuradora : public Maquina{
public:
    Perfuradora( int linha, int coluna, char direcao );
    Perfuradora( const Perfuradora& outro );
    Perfuradora& operator=( const Perfuradora& outro );

    Maquina* clone() const override;

    string opera( Fabrica& fabrica_ref ) override;
    bool estaProntaParaTratarItem() override;

private:
    static const char simbolo = 'P';
    static const int custo = Settings::perfuradora_custo;
    static const int custo_melhoria = Settings::perfuradora_melhoria_custo;
    static const int efeito_melhoria = Settings::perfuradora_melhoria_reducao_prob;
    static const int max_melhorias = -1;
    static const int prob_perda = Settings::perfuradora_prob_perda;
    static const int capacidade = Settings::perfuradora_capacidade;
    static const int periodo = Settings::perfuradora_periodo;
    inline static const string itens_que_aceita = "";
    inline static const string itens_que_envia = "fsg";
};


#endif //PERFURADORA_H
