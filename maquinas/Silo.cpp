//
// Created by miguel on 21/11/2026.
//

#include "Silo.h"


Silo::Silo(char direcao)
    : Maquina(direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Silo::opera() {
    string itemPerdido = perdeItem();
    return itemPerdido;
}

