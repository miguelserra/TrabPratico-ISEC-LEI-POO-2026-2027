//
// Created by miguel on 21/11/2026.
//

#include "Silo.h"


Silo::Silo( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria
               , prob_perda, periodo, capacidade, itens_que_aceita, itens_que_envia ) {}

Silo::Silo( const Silo& outro ) : Maquina( outro ) {}

Silo& Silo::operator=( const Silo& outro ) {
    Maquina::operator=( outro );
    return *this;
}

Maquina* Silo::clone() const {
    return new Silo( *this );
}

string Silo::opera( Fabrica& fabrica_ref ) {
    ostringstream output;
    output << Maquina::perdeItem();
    output << Maquina::transfereItem( fabrica_ref );

    return output.str();
}

bool Silo::estaProntaParaTratarItem() {
    Maquina::decrementaTempoAteNovoItem();
    if ( !Maquina::estaProntaParaTratarItem() ) { return false; }
    return true;
}
