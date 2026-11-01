//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_FABRICA_H
#define PROJCLION_FABRICA_H

#include <string>
#include "Settings.h"
#include "Terreno.h"

using namespace std;

class Fabrica {

public:

    Fabrica(int numero_linhas, int numero_colunas);
    Fabrica(string nome_ficheiro_txt);

    string obtemAreaFabrica() const;
    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    int obtemQtdCreditos() const;
    //int obtemQtdMaquinas() const;
    //int obtemQtdEngenheiros() const;
    string resumo() const;

private:
    void validaInputAreaFabrica(int numero_linhas, int numero_colunas);

private:
    int tam_vert;
    int tam_horiz;
    int num_creditos;
    //int num_maquinas;
    //int num_engenheiros;
    Terreno area[Settings::fabrica_max_linhas][Settings::fabrica_max_colunas];

};


#endif //PROJCLION_FABRICA_H
