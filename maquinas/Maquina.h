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

    static Maquina * criaMaquinaNaFabrica(char simbolo_maq, int pos_fab_linha, int pos_fab_coluna, char direcao_saida);

    pair<int, int> obtemCoordPosFabrica() const;

    void adiciona1Engenheiro();
    void remove1Engenheiro();
    int obtemNumEngenheiros() const;
    int obtemCustoCompra() const;
    int obtemCustoMelhoria() const;
    char obtemSimbolo() const;
    void defineDirecao(char dir);
    char obtemDirecao() const;
    int obtemCapacidade() const;
    int obtemPeriodoOperacao() const;

    int obtemNumItensTotal() const;
    string obtemPosicaoABC() const;
    string obtemDesignacao() const;
    string obtemInfo() const;

    Item* obtemPtrPrimeiroItem();


    virtual string listaItems() const;
    virtual bool recebePtrItem(Item* pitem);
    virtual string opera(Fabrica& fabrica_ref) = 0;
    virtual bool estaProntaParaTratarItem();
    virtual bool investimentoMelhoria();
    virtual string obtemInfoMelhoria() const;

protected:
    Maquina( int linha, int coluna, char dir, char simbolo, int custo, int custo_melhoria, int efeito_melhoria,
             int prob_perda, int periodo_opera, int capacidade_itens, string itens_que_aceita, string itens_que_envia );

    void adicionaPtrItem(Item *pitem);
    void defineSimbolo(char novo_simbolo);
    void definePeriodoOperacao(int novo_periodo);
    string transfereItem(Fabrica &fab_ref);
    string perdeItem();
    void trocaItem(Item *pitem_novo, int idx_posicao_lista = 0);
    void removePtrPrimeiroItem();

private:
    Maquina* obtemPtrMaquinaVizinha(Fabrica &fabrica_ref) const;
    bool itemNaLista(const Item *item, const string &lista_simbolos_items);

private:
    char direcao_saida;
    char simbolo_maquina;
    string designacao_maquina;
    int custo_compra;
    int custo_melhoria;
    int efeito_melhoria;
    int prob_perder_item;
    int num_itens;
    int num_engenheiros;
    int periodo_operacao;
    int tics_ate_novo_item;
    int capacidade;

    string itens_que_aceita;
    string itens_que_envia;

    Item** plista_items;
    map<char, pair<int, int>> coor_posicoes_vizinhas;

};


#endif //MAQUINA_H
