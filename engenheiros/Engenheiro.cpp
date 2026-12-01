//
// Created by miguel on 30/11/2026.
//

#include "Engenheiro.h"

int Engenheiro::proximo_id = 0;

Engenheiro::Engenheiro(string nome) : nome(nome), id(++proximo_id), pmaquina_associada(nullptr) {}
