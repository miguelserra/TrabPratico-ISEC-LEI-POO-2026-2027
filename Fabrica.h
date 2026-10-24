//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_FABRICA_H
#define PROJCLION_FABRICA_H

#include <string>
#include "Settings.h"
#include "PosicaoAreaFabrica.h"

using namespace std;

class Fabrica {

public:
    Fabrica(int numero_de_linhas, int numero_de_colunas);

    void incrementaTicks(int ticks);

    int obtemInstanteAtual() const;
    int obtemQtdCreditos() const;
    int obtemQtdMaquinas() const;
    int obtemQtdEngenheiros() const;
    string resumoUltimoInstante() const;

private:
    int instante;
    int creditos;
    PosicaoAreaFabrica posicoes[Settings::ecra_max_linhas][Settings::fabrica_max_colunas];

};


#endif //PROJCLION_FABRICA_H
