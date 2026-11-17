//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_SIMULADOR_H
#define PROJCLION_SIMULADOR_H

#include <string>
#include "Settings.h"
#include "PosicaoFabrica.h"

using namespace std;

class Simulador {

public:

    Simulador();

    int criaFabrica(int numero_linhas, int numero_colunas);
    int carregaFabrica(string nome_ficheiro_txt);
    void limpaPosicoes();

    string obtemTerrenosString() const;
    string obtemInfoCompletaPosicao(int linha, int coluna);
    bool existeFabrica() const;
    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    int obtemNumCreditos() const;
    int obtemInstante() const;
    int obtemNumMaquinas() const;
    int obtemNumEngenheiros() const;
    string resumoUltimoInstante() const;

private:
    bool fabrica_criada;
    int num_linhas;
    int num_colunas;
    int num_creditos;
    int instante;
    int num_maquinas;
    int num_engenheiros;
    PosicaoFabrica posicoes[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
};


#endif //PROJCLION_SIMULADOR_H
