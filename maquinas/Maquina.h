//
// Created by miguel on 21/11/2026.
//

#ifndef MAQUINA_H

#define MAQUINA_H

#include <string>

#include "../itens/Item.h"
#include "../terrenos/Terreno.h"

using namespace std;

class Maquina {

public:
    virtual ~Maquina();

    bool defineMorada(Terreno* pterreno);
    Item* obtemPtrPrimeiroItem();
    void removePtrPrimeiroItem();
    bool recebePItem(Item* pitem); //serve para a extraçao tb
    string perdeItem();
    string listaItems() const;
    void defineDirecao(char dir);
    char obtemDirecao() const;
    bool alocaEngenheiro();
    int obtemCustoCompra() const;
    int obtemCustoMelhoria() const;
    int obtemPeriodoOperacao() const;
    int obtemCapacidade() const;
    int obtemNumItens() const;
    char obtemSimboloMaquina() const;
    string obtemDescricaoMaquina() const;

    /*virtual bool aplicaMelhoria();*/
    virtual string opera() = 0;

protected:
    Maquina(char dir, char simbolo, int custo, int custo_melhoria, int prob_perda,
                int periodo_operacao, int capacidade_itens, string itens_validos);

private:
    char direcao;
    char simbolo;
    int custo_compra;
    int custo_melhoria;
    int prob_perder_item;
    int num_itens;
    int num_engenheiros;
    int periodo;
    int capacidade;
    Terreno* pterreno_morada;
    string itens_validos;
    Item** plista_items;
    string descricao;
    //Engenheiro** plista_engenheiros
};


#endif //MAQUINA_H
