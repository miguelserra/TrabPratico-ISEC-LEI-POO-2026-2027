//
// Created by miguel on 22/11/2026.
//

#include "Oficina.h"


Oficina::Oficina(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos)
    , num_plaquinhas_grandes_ferro(0), num_jerricans_agua(0), num_pazadas_silicio_puro(0){}


bool Oficina::recebePtrItem(Item *pitem) {

    if (pitem == nullptr) { return false; }

    if (pitem->obtemSimbolo() == 'p' && num_plaquinhas_grandes_ferro < capacidade_ferro) {
        num_plaquinhas_grandes_ferro++;
    }
    else if (pitem->obtemSimbolo() == 'a' && num_jerricans_agua < capacidade_agua) {
        num_jerricans_agua++;
    }
    else if (pitem->obtemSimbolo() == 'i' && num_pazadas_silicio_puro < capacidade_silicio) {
        num_pazadas_silicio_puro++;
    }
    else {
        return false;
    }

    delete pitem;
    return true;
}

bool Oficina::estaProntaParaProduzirItem() {

    if ( !Maquina::estaProntaParaProduzirItem() ) { return false; }

    if ( num_plaquinhas_grandes_ferro < capacidade_ferro
        && num_jerricans_agua < capacidade_agua
        && num_pazadas_silicio_puro < capacidade_silicio) {
        return false;
    }

    return true;
}

string Oficina::opera(Fabrica &fabrica_ref) {
    //tenta entrega
    return "";
}


