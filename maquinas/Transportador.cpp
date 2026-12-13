//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"
#include "../auxiliares/Tradutor.h"

Transportador::Transportador( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simboloDirTransportador.at( direcao ), custo, custo_melhoria
               , efeito_melhoria, prob_perda, periodo, capacidade, itens_que_aceita, itens_que_envia ) {}

Transportador::Transportador( const Transportador& outro ) : Maquina( outro ) {}

Transportador& Transportador::operator=( const Transportador& outro ) {
    Maquina::operator=( outro );
    return *this;
}

Maquina* Transportador::clone() const {
    return new Transportador( *this );
}

string Transportador::opera( Fabrica& fabrica_ref ) {
    ostringstream output;
    output << Maquina::perdeItem();
    output << Maquina::transfereItem( fabrica_ref );

    if ( Maquina::obtemNumItens() == 0 ) {
        Maquina::defineSimbolo( simboloDirTransportador.at( Maquina::obtemDirecao() ) );
    }
    else {
        Maquina::defineSimbolo( Maquina::obtemPtrPrimeiroItem()->obtemSimbolo() );
    }

    return output.str();
}

bool Transportador::estaProntaParaTratarItem() {
    Maquina::decrementaTempoAteNovoItem();
    if ( !Maquina::estaProntaParaTratarItem() ) { return false; }
    return true;
}

void Transportador::defineDirecao( char dir ) {
    Maquina::defineDirecao( dir );

    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem != nullptr ) {
        Maquina::defineSimbolo( pitem->obtemSimbolo() );
    }
    else {
        Maquina::defineSimbolo( simboloDirTransportador.at( dir ) );
    }
}
