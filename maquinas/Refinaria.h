//
// Created by miguel on 22/11/2026.
//

#ifndef REFINARIA_H
#define REFINARIA_H


#include "Maquina.h"
#include "../Settings.h"


class Refinaria : public Maquina{
public:
    Refinaria( int linha, int coluna, char direcao );
    Refinaria( const Refinaria& outro );
    Refinaria& operator=( const Refinaria& outro );

    Maquina* clone() const override;

    string opera( Fabrica& fabrica_ref ) override;
    bool estaProntaParaTratarItem() override;

private:
    static const char simbolo = 'R';
    static const int custo = Settings::refinaria_custo;
    static const int custo_melhoria = 0;
    static const int efeito_melhoria = 0;
    static const int max_melhorias = -1;
    static const int prob_perda = 0;
    static const int capacidade = 1;
    static const int periodo = Settings::refinaria_duracao;
    inline static const string itens_que_aceita = "fsg";
    inline static const string itens_que_envia = "pia";

    bool transformou_materia_prima;
};


#endif //REFINARIA_H
