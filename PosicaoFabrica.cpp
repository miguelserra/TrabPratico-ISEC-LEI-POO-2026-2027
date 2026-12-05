//
// Created by miguel on 29/11/2026.
//

#include "PosicaoFabrica.h"
#include "maquinas/Maquina.h"
#include "terrenos/Terreno.h"

PosicaoFabrica::PosicaoFabrica() : pterreno(nullptr), pmaquina(nullptr) {}

PosicaoFabrica::~PosicaoFabrica() {
    delete pterreno;
    delete pmaquina;
}

Terreno* PosicaoFabrica::obtemPtrTerreno() const { return pterreno; }
Maquina* PosicaoFabrica::obtemPtrMaquina() const { return pmaquina; }

bool PosicaoFabrica::atribuiTerreno(Terreno* pterr) {
    if (pterr == nullptr) {
        return false;
    }
    delete pterreno;
    pterreno = pterr;
    return true;
}

bool PosicaoFabrica::atribuiMaquina(Maquina* pmaq) {
    if (pmaq == nullptr) {return false;}
    pmaquina = pmaq;
    return true;
}

void PosicaoFabrica::removeMaquina() {
    delete pmaquina;
    pmaquina = nullptr;
}

