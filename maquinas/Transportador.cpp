//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"
#include "../auxiliares/Tradutor.h"

Transportador::Transportador(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simboloDirTransportador.at(direcao),
              custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}


string Transportador::opera(Fabrica &fabrica_ref) {

    ostringstream output;
    output << Maquina::opera(fabrica_ref);

    if (Maquina::obtemNumItensTotal() == 0) {
        Maquina::defineSimbolo( simboloDirTransportador.at(Maquina::obtemDirecao()) );
    }else {
        Maquina::defineSimbolo( Maquina::obtemPtrPrimeiroItem()->obtemSimbolo() );
    }

    return output.str();

}


