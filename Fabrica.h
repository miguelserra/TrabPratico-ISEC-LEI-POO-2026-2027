//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_FABRICA_H
#define PROJCLION_FABRICA_H

#include <string>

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
    const static int TAMHORIZMAX = 26;
    const static int TAMVERTMAX = 26;

    int instante;
    int creditos;
    int posicoes[];

};


#endif //PROJCLION_FABRICA_H
