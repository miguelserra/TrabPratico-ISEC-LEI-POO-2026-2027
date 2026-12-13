//
// Created by miguel on 29/11/2026.
//

#include "PosicaoFabrica.h"
#include "../maquinas/Maquina.h"
#include "../terrenos/Terreno.h"

PosicaoFabrica::PosicaoFabrica() : pterreno( nullptr ), pmaquina( nullptr ) {}


PosicaoFabrica::PosicaoFabrica( const PosicaoFabrica& outro ) : pterreno( nullptr ), pmaquina( nullptr ) {
    if ( outro.pterreno != nullptr ) { pterreno = outro.pterreno->clone(); }
    if ( outro.pmaquina != nullptr ) { pmaquina = outro.pmaquina->clone(); }
}

PosicaoFabrica& PosicaoFabrica::operator=( const PosicaoFabrica& outro ) {
    Terreno* pter_tmp = nullptr;
    if ( outro.pterreno != nullptr ) { pter_tmp = outro.pterreno->clone(); }
    swap( pterreno, pter_tmp );
    delete pter_tmp;

    Maquina* pmaq_tmp = nullptr;
    if ( outro.pmaquina != nullptr ) { pmaq_tmp = outro.pmaquina->clone(); }
    swap( pmaquina, pmaq_tmp );
    delete pmaq_tmp;

    return *this;
}


PosicaoFabrica::~PosicaoFabrica() {
    delete pterreno;
    delete pmaquina;
}


Terreno* PosicaoFabrica::obtemPtrTerreno() const { return pterreno; }
Maquina* PosicaoFabrica::obtemPtrMaquina() const { return pmaquina; }


bool PosicaoFabrica::atribuiTerreno( Terreno* pterr ) {
    if ( pterr == nullptr ) {
        return false;
    }
    delete pterreno;
    pterreno = pterr;
    return true;
}

bool PosicaoFabrica::atribuiMaquina( Maquina* pmaq ) {
    if ( pmaq == nullptr ) { return false; }
    pmaquina = pmaq;
    return true;
}

void PosicaoFabrica::removeMaquina() {
    delete pmaquina;
    pmaquina = nullptr;
}
