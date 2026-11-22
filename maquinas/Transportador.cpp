//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"


static char obtemSimbolo(const char dir ) {
    if (dir == 'c') { return '^'; }
    if (dir == 'b') { return 'v'; }
    if (dir == 'e') { return '<'; }
    if (dir == 'd') { return '>'; }
    return '?';
}

Transportador::Transportador(char direcao)
    : Maquina(direcao, obtemSimbolo(direcao), custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

void Transportador::opera() {
}


