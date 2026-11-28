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
    int obtemQtdMateriaPrima() const;
    bool removeMaquinaInstalada();

    virtual bool instalaMaquina(Maquina* pmaquina) = 0;

protected:
    Terreno(char simbolo, string tipo, int qtd_MIN_materia_prima, int qtd_MAX_materia_prima);

private:
    char simbolo_terreno;
    string tipo_terreno;
    int qtd_materia_prima;
    Maquina* pmaquina_instalada;
};



#endif //TERRENO_H
