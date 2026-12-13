//
// Created by miguel on 22/11/2026.
//

#ifndef TRANSPORTADOR_H
#define TRANSPORTADOR_H

#include "Maquina.h"
#include "../Settings.h"


class Transportador : public Maquina{
public:
    Transportador( int linha, int coluna, char direcao );
    Transportador( const Transportador& outro );
    Transportador& operator=( const Transportador& outro );

    Maquina* clone() const override;


    string opera( Fabrica& fabrica_ref ) override;
    bool estaProntaParaTratarItem() override;
    void defineDirecao( char dir ) override;

private:
    static const int custo = Settings::transportador_custo;
    static const int custo_melhoria = 0;
    static const int efeito_melhoria = 0;
    static const int max_melhorias = -1;
    static const int prob_perda = 0;
    static const int capacidade = Settings::transportador_capacidade;
    static const int periodo = 1;
    inline static const string itens_que_aceita = "fsgpiak";
    inline static const string itens_que_envia = "fsgpiak";

    inline const static map<char, char> simboloDirTransportador{
                                                                    {'c', '^'},
                                                                    {'b', 'v'},
                                                                    {'e', '<'},
                                                                    {'d', '>'}
                                                                };
};


#endif //TRANSPORTADOR_H
