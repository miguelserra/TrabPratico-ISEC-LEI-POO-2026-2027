//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"
#include "../auxiliares/Tradutor.h"

Transportador::Transportador(char direcao)
    : Maquina(direcao, Tradutor::traduzDirecaoTransportador(direcao), custo, custo_melhoria,
        prob_perda, periodo, capacidade, itens_validos) {}

string Transportador::opera() {
    return "";
}


