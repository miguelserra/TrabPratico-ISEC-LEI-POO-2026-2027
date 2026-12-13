//
// Created by miguel on 21/11/2026.
//

#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>
#include <map>
#include "../itens/Item.h"
#include "../Settings.h"


using namespace std;

class Fabrica;

class Maquina{
public:
    Maquina( const Maquina& outro );
    Maquina& operator=( const Maquina& outro );
    virtual ~Maquina();

    virtual Maquina* clone() const = 0;

    static Maquina* criaMaquinaNaFabrica( char simbolo_maq, int pos_fab_linha, int pos_fab_coluna, char direcao_saida );

    pair<int, int> obtemCoordPosFabrica() const;

    void adiciona1Engenheiro();
    void remove1Engenheiro();
    int obtemNumEngenheiros() const;
    int obtemCustoCompra() const;
    int obtemCustoMelhoria() const;
    char obtemSimbolo() const;
    char obtemDirecao() const;
    int obtemCapacidade() const;
    int obtemPeriodoOperacao() const;

    int obtemNumItens() const;
    string obtemPosicaoABC() const;
    string obtemDesignacao() const;
    string obtemInfo() const;

    Item* obtemPtrPrimeiroItem();


    virtual void defineDirecao( char dir );
    virtual string listaItems() const;
    virtual bool recebePtrItem( Item* pitem );
    virtual string opera( Fabrica& fabrica_ref ) = 0;
    virtual bool estaProntaParaTratarItem() = 0;
    virtual bool aplicaMelhoria();
    virtual string obtemInfoMelhoria() const;

protected:
    Maquina( int linha, int coluna, char dir, char simbolo, int custo, int custo_melhoria, int efeito_melhoria,
             int prob_perda, int periodo_opera, int capacidade_itens, string itens_que_aceita, string itens_que_envia );

    void adicionaPtrItem( Item* pitem );
    void defineSimbolo( char novo_simbolo );
    void definePeriodoOperacao( int novo_periodo );
    string transfereItem( Fabrica& fab_ref );
    string perdeItem();
    void trocaItem( Item* pitem_novo, int idx_posicao_lista = 0 );
    void removePtrPrimeiroItem();
    void decrementaTempoAteNovoItem();

    static const int periodo_minimo = Settings::maquina_duracao_minima;
    static const int reducao_periodo_por_eng = Settings::engenheiro_reducao_duracao;

private:
    Maquina* obtemPtrMaquinaVizinha( Fabrica& fabrica_ref ) const;
    bool itemNaLista( const Item* item, const string& lista_simbolos_items );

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
    int tempo_ate_novo_item;
    int capacidade;

    string itens_que_aceita;
    string itens_que_envia;

    Item** plista_items;
    map<char, pair<int, int>> coor_posicoes_vizinhas;
};


#endif //MAQUINA_H
