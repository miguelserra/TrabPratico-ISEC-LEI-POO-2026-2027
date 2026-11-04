//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_FABRICA_H
#define PROJCLION_FABRICA_H

#include <string>
#include "Settings.h"
#include "PosicaoFabrica.h"

using namespace std;

class Fabrica {

public:

    Fabrica(int numero_linhas, int numero_colunas);
    Fabrica(string nome_ficheiro_txt);

    string obtemTerrenosString() const;
    string obtemInfoPosicao(int linha, int coluna);
    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    int obtemNumCreditos() const;
    int obtemInstante() const;
    int obtemNumMaquinas() const;
    int obtemNumEngenheiros() const;
    string resumoUltimoInstante() const;

private:
    int num_linhas;
    int num_colunas;
    int num_creditos;
    int instante;
    int num_maquinas;
    int num_engenheiros;
    PosicaoFabrica posicoes[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];
};


#endif //PROJCLION_FABRICA_H
