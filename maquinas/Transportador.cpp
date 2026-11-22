//
// Created by miguel on 22/11/2026.
//

#include "Transportador.h"


static char traduzSimbolo(const char dir ) {
    if (dir == 'c') { return '^'; }
    if (dir == 'b') { return 'v'; }
    if (dir == 'e') { return '<'; }
    if (dir == 'd') { return '>'; }
    return '?';
}

Transportador::Transportador(char direcao)
    : Maquina(direcao, traduzSimbolo(direcao), custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}

string Transportador::opera() {
}


