//
// Created by miguel on 22/11/2026.
//

#include "Oficina.h"


Oficina::Oficina(char direcao)
    : Maquina(direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Oficina::opera() {
    //tenta entrega
    return "";
}

