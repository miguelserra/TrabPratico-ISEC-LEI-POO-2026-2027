//
// Created by miguel on 22/11/2026.
//

#include "Oficina.h"


Oficina::Oficina(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Oficina::opera(Fabrica &fabrica_ref) {
    //tenta entrega
    return "";
}

