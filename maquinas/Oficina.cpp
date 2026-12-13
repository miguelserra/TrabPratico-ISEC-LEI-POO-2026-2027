//
// Created by miguel on 22/11/2026.
//

#include "Oficina.h"

#include "../itens/KitHabitat.h"


Oficina::Oficina( int linha, int coluna, char direcao )
    : Maquina( linha, coluna, direcao, simbolo, custo, custo_melhoria, efeito_melhoria, prob_perda,
               periodo, capacidade, itens_que_aceita, itens_que_envia )
    , num_plaquinhas_grandes_ferro( 0 ), num_jerricans_agua( 0 ), num_pazadas_silicio_puro( 0 ), recebeu_melhoria( false ) {}

Oficina::Oficina( const Oficina& outro )
    : Maquina( outro ), num_plaquinhas_grandes_ferro( outro.num_plaquinhas_grandes_ferro )
    , num_jerricans_agua( outro.num_jerricans_agua ), num_pazadas_silicio_puro( outro.num_pazadas_silicio_puro )
    , recebeu_melhoria( outro.recebeu_melhoria ) {
}


Oficina& Oficina::operator=( const Oficina& outro ) {

    Maquina::operator=( outro );

    num_plaquinhas_grandes_ferro = outro.num_plaquinhas_grandes_ferro;
    num_jerricans_agua = outro.num_jerricans_agua;
    num_pazadas_silicio_puro = outro.num_pazadas_silicio_puro;
    recebeu_melhoria = outro.recebeu_melhoria;

    return *this;
}

Maquina* Oficina::clone() const {
    return new Oficina( *this );
}

string Oficina::opera( Fabrica& fabrica_ref ) {
    //efeito de melhoria dos engenheiros
    int novo_periodo = Oficina::periodo - Maquina::obtemNumEngenheiros() * reducao_periodo_por_eng;

    //efeito de melhoria
    if ( recebeu_melhoria ) { novo_periodo -= efeito_melhoria; }

    definePeriodoOperacao( novo_periodo < periodo_minimo ? periodo_minimo : novo_periodo );


    ///////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    output << Maquina::perdeItem();
    output << Maquina::transfereItem( fabrica_ref );

    string coordABC = Maquina::obtemPosicaoABC();

    //PROCESSO DE PRODUÇAO  -------------------------------------------------------------------------------------------
    if ( !Oficina::estaProntaParaTratarItem() ) {
        //metodo reduz o tempo em 1 unidade na maquina
        return output.str();
    }

    Oficina::produzKitHabitat();

    output << "Oficina na posicao " << coordABC << ": produziu Kit de Habitat" << endl;
    return output.str();
}

string Oficina::listaItems() const {
    ostringstream output;
    output << Maquina::listaItems();
    output << " p:" << num_plaquinhas_grandes_ferro;
    output << " i:" << num_pazadas_silicio_puro;
    output << " a:" << num_jerricans_agua;
    return output.str();
}


bool Oficina::recebePtrItem( Item* pitem ) {
    if ( pitem == nullptr || obtemPtrPrimeiroItem() != nullptr ) {
        return false;
    }

    if ( pitem->obtemSimbolo() == 'p' && num_plaquinhas_grandes_ferro < capacidade_ferro ) {
        num_plaquinhas_grandes_ferro++;
    }
    else if ( pitem->obtemSimbolo() == 'a' && num_jerricans_agua < capacidade_agua ) {
        num_jerricans_agua++;
    }
    else if ( pitem->obtemSimbolo() == 'i' && num_pazadas_silicio_puro < capacidade_silicio ) {
        num_pazadas_silicio_puro++;
    }
    else {
        return false;
    }

    delete pitem; //limpa ja o ponteiro, nao precisa de o guardar, apenas o num de items recolhidos
    return true;
}


bool Oficina::estaProntaParaTratarItem() {
    //teste base: items = 0 e t = 0 ?

    if ( Maquina::obtemNumItens() == capacidade ) { return false; }

    if ( num_plaquinhas_grandes_ferro < capacidade_ferro
        || num_jerricans_agua < capacidade_agua
        || num_pazadas_silicio_puro < capacidade_silicio ) {
        return false;
    }

    Maquina::decrementaTempoAteNovoItem();

    if ( !Maquina::estaProntaParaTratarItem() ) { return false; }

    return true;
}

bool Oficina::aplicaMelhoria() {
    if ( recebeu_melhoria ) {
        return false;
    }
    int periodo_operacao_base = Maquina::obtemPeriodoOperacao();
    Maquina::definePeriodoOperacao( periodo_operacao_base - melhoria_periodo_oficina );
    Oficina::recebeu_melhoria = true;
    return true;
}

string Oficina::obtemInfoMelhoria() const {
    return recebeu_melhoria ? "Melhorada" : "Sem melhoria";
}


void Oficina::produzKitHabitat() {
    Item* pitem_kit_hab = new KitHabitat;
    Maquina::adicionaPtrItem( pitem_kit_hab );

    num_plaquinhas_grandes_ferro = 0;
    num_jerricans_agua = 0;
    num_pazadas_silicio_puro = 0;
}
