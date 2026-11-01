//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_POSICAOAREAFABRICA_H
#define PROJCLION_POSICAOAREAFABRICA_H

//#include "Maquina.h"

using namespace std;

class Terreno {
public:
    Terreno(char char_tipo_terreno);
    Terreno();
    char obtemTipoTerreno() const;
    bool redefineTipoTerreno(char char_tipo_terreno);
    // defineQtdMateriaPrima(int quantidade);
    //bool obtemDisponibilidadeMaquina();
    //bool defineMaquina();
private:
    char tipo;
    int qtd_materia_prima;
    //Maquina maquina;
};


#endif //PROJCLION_POSICAOAREAFABRICA_H
