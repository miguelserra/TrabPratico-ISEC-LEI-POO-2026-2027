//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"
#include "../auxiliares/Tradutor.h"

Transportador::Transportador(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, Tradutor::traduzDirecaoTransportador(direcao),
              custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Transportador::opera(Fabrica &fabrica_ref) {
    return "";
}


