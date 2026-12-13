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
    Terreno( const Terreno& outro ) = default;
    Terreno& operator=( const Terreno& outro ) = default;
    virtual ~Terreno() = default;

    virtual Terreno* clone() const = 0;

    static Terreno* criaTerrenoPorSimbolo(char simbolo);

    char obtemSimbolo() const;
    int obtemQuantidadeMateriaPrima() const;
    string obtemDesignacao() const;
    string obtemInfo() const;
    bool aceitaMaquinas() const;

    virtual Terreno *transformar();
    virtual Item *extracaoMatPrima() = 0;

protected:
    Terreno(char simbolo, string tipo, bool aceita_maquinas, int qtd_mat_prima = 0);
    void decrementaQtdMateriaPrima();

private:
    char simbolo_terreno;
    string designacao;
    bool aceita_maquinas;
    int qtd_materia_prima;
};



#endif //TERRENO_H
