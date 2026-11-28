//
// Created by miguel on 28/11/2026.
//

#ifndef TERRENO_H
#define TERRENO_H

#include <string>
#include "../maquinas/Maquina.h"

using namespace std;

class Terreno {
public:
    virtual ~Terreno();

    Maquina* obtemMaquinaInstalada() const;

    string obtemTipoTerreno() const;
    char obtemSimboloTerreno() const;
    string obtemInfoCompleta() const;
    int decrementaQtdMateriaPrima(int qtd);
    bool removeMaquinaInstalada();

    bool instalaMaquina(Maquina* pmaquina);

protected:
    Terreno(char simbolo, string tipo, bool aceita_maquinas);

private:
    char simbolo_terreno;
    string tipo_terreno;
    bool aceita_maquinas;
    int qtd_materia_prima;
    Maquina* pmaquina_instalada;
};



#endif //TERRENO_H
