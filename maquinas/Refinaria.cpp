//
// Created by miguel on 22/11/2026.
//

#include "Refinaria.h"
#include "../auxiliares/Tradutor.h"

Refinaria::Refinaria( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria
               , prob_perda, periodo, capacidade, itens_que_aceita, itens_que_envia ), transformou_materia_prima( false ) {}


Refinaria::Refinaria( const Refinaria& outro )
    : Maquina( outro ), transformou_materia_prima( outro.transformou_materia_prima ) {}


Refinaria& Refinaria::operator=( const Refinaria& outro ) {
    Maquina::operator=( outro );
    transformou_materia_prima = outro.transformou_materia_prima;
    return *this;
}

Maquina* Refinaria::clone() const {
    return new Refinaria( *this );
}


string Refinaria::opera( Fabrica& fabrica_ref ) {
    //efeito de melhoria dos engenheiros
    int novo_periodo = Refinaria::periodo - Maquina::obtemNumEngenheiros() * reducao_periodo_por_eng;
    definePeriodoOperacao( novo_periodo < periodo_minimo ? periodo_minimo : novo_periodo );

    ///////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    output << Maquina::perdeItem();
    output << Maquina::transfereItem( fabrica_ref );

    //PROCESSO DE TRANSFORMACAO ----------------------------------------------------------------------------------------
    //verifica se esta em condiçoes de transformar materia prima
    if ( !Refinaria::estaProntaParaTratarItem() ) { return output.str(); }

    string coordABC = Maquina::obtemPosicaoABC();

    //procura transformar item
    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem == nullptr ) {
        return output.str();
    }

    Item* pitem_transformado = pitem->transforma();
    if ( pitem_transformado != nullptr ) {
        Maquina::trocaItem( pitem_transformado );
        transformou_materia_prima = true;
        output << "Refinaria na posicao " << coordABC << ": produziu " << pitem_transformado->obtemDesignacao() << endl;
    }

    return output.str();
}

bool Refinaria::estaProntaParaTratarItem() {
    if ( Maquina::obtemNumItens() == 0 ) {
        transformou_materia_prima = false;
        return false;
    }

    if ( transformou_materia_prima ) { return false; }

    Maquina::decrementaTempoAteNovoItem();
    if ( !Maquina::estaProntaParaTratarItem() ) { return false; }

    return true;
}
