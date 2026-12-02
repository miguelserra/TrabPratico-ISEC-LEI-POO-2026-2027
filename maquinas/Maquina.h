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

    pair<int, int> obtemCoordPosFabrica() const;

    bool alocaEngenheiro();
    int obtemCustoCompra() const;
    int obtemCustoMelhoria() const;
    char obtemSimbolo() const;
    void defineDirecao(char dir);
    char obtemDirecao() const;
    int obtemCapacidade() const;
    int obtemNumItensTotal() const;
    string obtemPosicaoABC() const;
    string obtemDesignacao() const;
    string listaItems() const;
    string obtemInfo() const;

    Item* obtemPtrPrimeiroItem();
    void removePtrPrimeiroItem();

    void trocaItem(Item *pitem_novo, int idx_posicao_lista = 0);
    string perdeItem();

    /*virtual bool aplicaMelhoria();*/
    virtual bool recebePtrItem(Item* pitem);
    virtual string opera(Fabrica& fabrica_ref);
    virtual bool estaProntaParaProduzirItem();

protected:
    Maquina( int linha, int coluna, char dir, char simbolo, int custo, int custo_melhoria,
             int prob_perda, int periodo_opera, int capacidade_itens, string itens_validos );

    void adicionaPtrItem(Item *pitem);
    void defineSimbolo(char novo_simbolo);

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
    int tics_ate_novo_item;
    int capacidade;

    string itens_validos;
    Item** plista_items;

    map<char, pair<int, int>> coor_posicoes_vizinhas;
    //Engenheiro** plista_engenheiros
};


#endif //MAQUINA_H
