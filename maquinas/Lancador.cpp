//
// Created by miguel on 22/11/2026.
//

#include "Lancador.h"

#include "../fabrica/Fabrica.h"

Lancador::Lancador( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria, prob_perda
               , periodo, capacidade, itens_que_aceita, itens_que_envia ) {}


Lancador::Lancador( const Lancador& outro ) : Maquina( outro ) {}


Lancador& Lancador::operator=( const Lancador& outro ) {
    Maquina::operator=( outro );
    return *this;
}

Maquina* Lancador::clone() const {
    return new Lancador( *this );
}


string Lancador::opera( Fabrica& fabrica_ref ) {
    //efeito de melhoria dos engenheiros
    int novo_periodo = Lancador::periodo - Maquina::obtemNumEngenheiros() * reducao_periodo_por_eng;
    definePeriodoOperacao( novo_periodo < periodo_minimo ? periodo_minimo : novo_periodo );

    ///////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    string coordABC = Maquina::obtemPosicaoABC();


    // PROCESSO DE PREPARACAO  ------------------------------------------------------------------------------------------
    if ( !Lancador::estaProntaParaTratarItem() ) { return output.str(); } //metodo reduz o tempo em 1 unidade na maquina

    Item* pitem = Maquina::obtemPtrPrimeiroItem();
    if ( pitem == nullptr ) {
        return output.str();
    }

    // PERDE ITEM? (NAO APAGAR!!!! DIFERENTE DOS OUTROS!!!
    // »»»» NAO CHAMA MAQUINA::OPERA DA CLASSE BASE PORQUE NAO TRANSFERE E O PERDE ITEM É SO NO LANÇAMENTO|!!!
    string perda = Maquina::perdeItem();
    output << perda;

    if ( !perda.empty() ) {
        return output.str();
    }

    // PROCESSO DE LANCAMENTO -------------------------------------------------------------------------------------------
    string designacao_item = pitem->obtemDesignacao();
    int creditos = pitem->obtemValor();
    fabrica_ref.contabilizaItemExportado( pitem->obtemSimbolo() );

    delete pitem;
    Maquina::removePtrPrimeiroItem();
    fabrica_ref.adicionaCreditos( creditos );

    output << "Lancador na posicao " << coordABC << ": enviou " << designacao_item << "para a Terra e adicionou ";
    output << creditos << " 'a fabrica" << endl;
    return output.str();
}

bool Lancador::estaProntaParaTratarItem() {
    Maquina::decrementaTempoAteNovoItem();

    if ( !Maquina::estaProntaParaTratarItem() ) { return false; }
    if ( Maquina::obtemNumItens() == 0 ) { return false; }

    return true;
}
