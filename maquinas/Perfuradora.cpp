//
// Created by miguel on 22/11/2026.
//

#include "Perfuradora.h"
#include "../fabrica/Fabrica.h"
#include "../auxiliares/Tradutor.h"

Perfuradora::Perfuradora( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria, prob_perda
               , periodo, capacidade, itens_que_aceita, itens_que_envia ) {}


Perfuradora::Perfuradora( const Perfuradora& outro ) : Maquina( outro ) {}


Perfuradora& Perfuradora::operator=( const Perfuradora& outro ) {
    Maquina::operator=( outro );
    return *this;
}

Maquina* Perfuradora::clone() const {
    return new Perfuradora( *this );
}

string Perfuradora::opera( Fabrica& fabrica_ref ) {
    //efeito de melhoria dos engenheiros
    int novo_periodo = Perfuradora::periodo - Maquina::obtemNumEngenheiros() * reducao_periodo_por_eng;
    definePeriodoOperacao( novo_periodo < periodo_minimo ? periodo_minimo : novo_periodo );

    ///////////////////////////////////////////////////////////////////////////////////////////////////
    ostringstream output;
    output << Maquina::transfereItem( fabrica_ref );

    //PROCESSO DE EXTRAÇAO ---------------------------------------------------------------------------------------------
    //verifica se esta em condiçoes de extrair materia prima
    if ( !Perfuradora::estaProntaParaTratarItem() ) {
        return output.str(); //metodo reduz o tempo em 1 unidade na maquina
    }

    string coordABC = Maquina::obtemPosicaoABC();
    auto [pos_linha, pos_coluna] = Maquina::obtemCoordPosFabrica();

    Terreno* pterr = fabrica_ref.obtemPosicao( pos_linha, pos_coluna ).obtemPtrTerreno();

    if ( pterr == nullptr ) {
        output << "Perfuradora na posicao " << coordABC << ": [ERRO] nenhum terreno definido na posicao da fabrica" << endl;
        return output.str();
    }

    //procura extrair item
    Item* pitem = pterr->extracaoMatPrima();
    if ( pitem == nullptr ) {
        return output.str();
    }

    //guardar item na lista
    Maquina::adicionaPtrItem( pitem );

    output << "Perfuradora na posicao " << coordABC << ": extraiu " << pitem->obtemDesignacao() << endl;

    //PERDFE ITEM APOS RECOLHER?
    output << Maquina::perdeItem();

    return output.str();
}

bool Perfuradora::estaProntaParaTratarItem() {
    if ( Maquina::obtemNumItens() == capacidade ) {
        return false;
    }

    Maquina::decrementaTempoAteNovoItem();

    if ( !Maquina::estaProntaParaTratarItem() ) {
        return false;
    }
    return true;
}
