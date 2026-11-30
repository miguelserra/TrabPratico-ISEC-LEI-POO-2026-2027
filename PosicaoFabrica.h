//
// Created by miguel on 29/11/2026.
//

#ifndef POSICAOFABRICA_H
#define POSICAOFABRICA_H

#include "maquinas/Maquina.h"
#include "terrenos/Terreno.h"

class PosicaoFabrica {
public:
    PosicaoFabrica();
    ~PosicaoFabrica();
    Terreno* obtemPtrTerreno() const;
    Maquina* obtemPtrMaquina() const;
    bool atribuiTerreno(Terreno* pterr);
    bool atribuiMaquina(Maquina* pmaq);
    bool removeMaquina();


private:
    string coordABC;
    Terreno* pterreno;
    Maquina* pmaquina;
};

#endif //POSICAOFABRICA_H
