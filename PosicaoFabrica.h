//
// Created by miguel on 18/10/2026.
//

#ifndef POSICAOFABRICA_H
#define POSICAOFABRICA_H

#include <string>
#include "maquinas/Maquina.h"

using namespace std;

class PosicaoFabrica {
public:
    PosicaoFabrica(char char_tipo_terreno);
    PosicaoFabrica();
    ~PosicaoFabrica();
    Maquina* obtemMaquinaInstalada() const;
    bool instalaMaquina(Maquina* pmaquina);
    bool removeMaquinaInstalada();
    char obtemTipoTerreno() const;
    char obtemSimboloTerreno() const;
    bool redefineTipoTerreno(char char_tipo_terreno);
    int obtemQtdMateriaPrima() const;

    string obtemInfoCompleta() const;
private:
    char tipo;
    char simbolo;
    int qtd_materia_prima;
    Maquina* pmaquina_instalada;
};


#endif //POSICAOFABRICA_H
