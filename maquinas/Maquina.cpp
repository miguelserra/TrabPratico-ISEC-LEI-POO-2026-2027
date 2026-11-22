//
// Created by miguel on 21/11/2026.
//

#include "Maquina.h"
#include "../auxiliares/Random.h"

Maquina::Maquina(char dir, char simbolo, int custo, int custo_melhoria, int prob_perda, int periodo_operacao,
                int capacidade_itens, string itens_validos)
        : direcao(dir), simbolo(simbolo), custo_compra(custo), custo_melhoria(custo_melhoria), prob_perder_item(prob_perda),
            num_itens(0),num_engenheiros(0), periodo(periodo_operacao), capacidade(capacidade_itens),
            itens_validos(itens_validos), plista_items(nullptr){}


Maquina::~Maquina() {
    for (int i=0; i<num_itens; ++i) {
        delete plista_items[i];
    }
    delete[] plista_items;
}

Item* Maquina::obtemPtrPrimeiroItem() {
    return plista_items[0];
}

void Maquina::apagaPtrPrimeiroItem() {
    Item** tmp = new Item*[num_itens-1];
    for (int i=0; i < num_itens; ++i) {
        tmp[i] = plista_items[i+1];
    }
    delete plista_items[0];
    plista_items = tmp;
    delete[] tmp;
    num_itens--;

    if (num_itens == 0){ plista_items = nullptr; }
}

bool Maquina::recebePItem(Item *pitem) {

    if (num_itens == capacidade) { return false; }

    bool valido = false;
    for (int i=0; i<(int)itens_validos.length(); ++i) {
        if (pitem->obtemSimbolo() == itens_validos[i]) {
            valido = true;
            break;
        }
    }
    if (!valido) { return false; }

    Item** tmp = new Item*[num_itens+1];
    for (int i=0; i < num_itens; ++i) { //se num_itens=0 nem entra
        tmp[i] = plista_items[i];
    }
    tmp[num_itens] = pitem;
    plista_items = tmp;
    delete[] tmp;
    num_itens++;

    return true;
}

string Maquina::perdeItem() {
    if (num_itens == 0 || plista_items == nullptr || Random::getRandom(100) < prob_perder_item) {
        return "";
    }
    string designacao = plista_items[0]->obtemDesignacao();
    apagaPtrPrimeiroItem();
    return designacao;
}

void Maquina::defineDirecao(char dir) {
    direcao = dir;
}

char Maquina::obtemDirecao() const          { return direcao;        }
int Maquina::obtemCustoCompra() const       { return custo_compra;   }
int Maquina::obtemCustoMelhoria() const     { return custo_melhoria; }
int Maquina::obtemPeriodoOperacao() const   { return periodo;        }
int Maquina::obtemCapacidade() const        { return capacidade;     }
char Maquina::obtemSimboloMaquina() const          { return simbolo;        }


