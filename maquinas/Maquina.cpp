//
// Created by miguel on 21/11/2026.
//

#include "Maquina.h"
#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"

Maquina::Maquina(char dir, char simbolo, int custo, int custo_melhoria, int prob_perda, int periodo_operacao,
                 int capacidade_itens, string itens_validos)
        : direcao(dir), simbolo(simbolo), custo_compra(custo), custo_melhoria(custo_melhoria), prob_perder_item(prob_perda),
            num_itens(0),num_engenheiros(0), periodo(periodo_operacao), capacidade(capacidade_itens),
            itens_validos(itens_validos), plista_items(nullptr), descricao(Tradutor::traduzSimboloMaquina(simbolo)){}


Maquina::~Maquina() {
    for (int i=0; i<num_itens; ++i) {
        delete plista_items[i];
    }
    delete[] plista_items;
}


bool Maquina::defineMorada(Terreno* pterreno) {
    if (pterreno == nullptr) { return false; }
    pterreno_morada = pterreno;
    return true;
}


Item* Maquina::obtemPtrPrimeiroItem() {
    if (num_itens == 0 || plista_items == nullptr) {
        return nullptr;
    }
    return plista_items[0];
}


void Maquina::removePtrPrimeiroItem() {
    if (num_itens == 0 || plista_items == nullptr) {
        return;
    }

    Item** tmp = new Item*[num_itens-1];
    for (int i=0; i < num_itens-1; ++i) {
        tmp[i] = plista_items[i+1];
    }

    delete[] plista_items;
    plista_items = tmp;
    num_itens--;

    if (num_itens == 0) {
        delete[] plista_items;
        plista_items = nullptr;
    }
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
    delete[] plista_items;
    plista_items = tmp;
    num_itens++;

    return true;
}

string Maquina::perdeItem() {
    if (num_itens == 0 || plista_items == nullptr || Random::getRandom(100) < prob_perder_item) {
        return "";
    }
    Item* pitem = plista_items[0];
    string designacao = pitem->obtemDesignacao();
    removePtrPrimeiroItem();
    delete pitem;
    return designacao;
}

string Maquina::listaItems() const {
    string output_str = "";
    for (int i=0; i<num_itens; ++i) {
        output_str += plista_items[i]->obtemSimbolo();
    }
    return output_str;
}

void Maquina::defineDirecao(char dir)           { direcao = dir;         }
char Maquina::obtemDirecao() const              { return direcao;        }
int Maquina::obtemCustoCompra() const           { return custo_compra;   }
int Maquina::obtemCustoMelhoria() const         { return custo_melhoria; }
int Maquina::obtemPeriodoOperacao() const       { return periodo;        }
int Maquina::obtemCapacidade() const            { return capacidade;     }
int Maquina::obtemNumItens() const              { return num_itens;      }
char Maquina::obtemSimboloMaquina() const       { return simbolo;        }
string Maquina::obtemDescricaoMaquina() const   { return descricao;    }


