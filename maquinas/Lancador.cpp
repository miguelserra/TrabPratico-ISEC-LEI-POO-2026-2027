//
// Created by miguel on 22/11/2026.
//

#include "Lancador.h"

Lancador::Lancador(char direcao)
    : Maquina(direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Lancador::opera() {
    //tenta entrega
    return "";
}