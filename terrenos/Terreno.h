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

    bool instalaMaquina(Maquina* pmaquina);
    int libertaMaquinaInstalada();
    int liquidaMaquinaInstalada();
    Maquina* obtemMaquinaInstalada() const;

    char obtemSimboloTerreno() const;
    string obtemInfoCompleta() const;

    virtual Item *extracaoMatPrima() = 0;
    virtual Terreno* transforma() = 0;

protected:
    Terreno(char simbolo, string tipo, bool aceita_maquinas, int qtd_mat_prima = 0);
    void decrementaQtdMateriaPrima();

private:
    char simbolo_terreno;
    string tipo_terreno;
    bool aceita_maquinas;
    int qtd_materia_prima;
    Maquina* pmaquina_instalada;
};



#endif //TERRENO_H
