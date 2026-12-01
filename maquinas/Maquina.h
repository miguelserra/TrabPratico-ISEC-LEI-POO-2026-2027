//
// Created by miguel on 21/11/2026.
//

#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>
#include <map>
#include "../itens/Item.h"
//Forward Declaration
class Fabrica; //Usei o chatGPT aqui - tava a ter circularidade de declarações

using namespace std;

class Maquina {

public:
    virtual ~Maquina();

    Item* obtemPtrPrimeiroItem();
    void removePtrPrimeiroItem();
    bool recebePtrItem(Item* pitem); //serve para a extraçao tb
    string perdeItem();
    string listaItems() const;

    pair<int, int> obtemCoordPosFabrica() const;
    void defineDirecao(char dir);
    char obtemDirecao() const;
    bool alocaEngenheiro();
    int obtemCustoCompra() const;
    int obtemCustoMelhoria() const;

    bool estaProntaParaProduzirItem();
    int obtemCapacidade() const;
    int obtemNumItens() const;
    char obtemSimbolo() const;
    string obtemDesignacao() const;
    string obtemInfo() const;

    /*virtual bool aplicaMelhoria();*/
    virtual string opera(Fabrica& fabrica_ref);


protected:
    Maquina( int linha, int coluna, char dir, char simbolo, int custo, int custo_melhoria,
             int prob_perda, int periodo_opera, int capacidade_itens, string itens_validos );

    void adicionaPtrItem(Item *pitem);


private:
    Maquina* obtemPtrMaquinaVizinha(Fabrica &fabrica_ref) const;

private:
    char direcao;
    char simbolo;
    string designacao;
    int custo_compra;
    int custo_melhoria;
    int prob_perder_item;
    int num_itens;
    int num_engenheiros;
    int periodo_operacao;
    int ticks_ate_novo_item;
    int capacidade;
    string itens_validos;
    Item** plista_items;

    map<char, pair<int, int>> coor_posicoes_vizinhas;
    //Engenheiro** plista_engenheiros
};


#endif //MAQUINA_H
