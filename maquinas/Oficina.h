//
// Created by miguel on 22/11/2026.
//

#ifndef OFICINA_H
#define OFICINA_H

#include "Maquina.h"
#include "../Settings.h"

class Oficina : public Maquina{

public:
    Oficina(int linha, int coluna, char direcao);

    string opera(Fabrica &fabrica_ref) override;

private:
    static const char simbolo = 'O';
    static const int custo = Settings::oficina_custo;
    static const int custo_melhoria = Settings::oficina_melhoria_custo;
    static const int efeito_melhoria = Settings::oficina_melhoria_reducao_duracao;
    static const int max_melhorias = Settings::oficina_melhoria_max;
    static const int prob_perda = 0;
    static const int capacidade = 1;
    static const int periodo = Settings::oficina_duracao;
    inline static const string itens_validos = "pia";


    static const int period = Settings::perfuradora_periodo;
};

#endif //OFICINA_H
