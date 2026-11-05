//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_POSICAOAREAFABRICA_H
#define PROJCLION_POSICAOAREAFABRICA_H

//#include "Maquina.h"
#include <string>

using namespace std;

class PosicaoFabrica {
public:
    PosicaoFabrica(char char_tipo_terreno);
    PosicaoFabrica();
    char obtemTipoTerreno() const;
    bool redefineTipoTerreno(char char_tipo_terreno);
    int obtemQtdMateriaPrima() const;
    string obtemInfoCompleta();
private:
    char tipo;
    int qtd_materia_prima;
};


#endif //PROJCLION_POSICAOAREAFABRICA_H
