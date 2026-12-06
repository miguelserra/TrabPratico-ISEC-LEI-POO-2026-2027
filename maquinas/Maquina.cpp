//
// Created by miguel on 21/11/2026.
//

#include "Maquina.h"

#include "Lancador.h"
#include "Oficina.h"
#include "Perfuradora.h"
#include "Refinaria.h"
#include "Silo.h"
#include "Transportador.h"
#include "../Fabrica.h"
#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"

Maquina::Maquina(int linha, int coluna, char dir, char simbolo, int custo, int custo_melhoria, int efeito_melhoria,
                 int prob_perda, int periodo_opera, int capacidade_itens, string itens_q_aceita, string itens_q_envia)
        : direcao_saida(dir), simbolo_maquina(simbolo), designacao_maquina(Tradutor::traduzSimboloMaquina(simbolo))
        , custo_compra(custo), custo_melhoria(custo_melhoria), efeito_melhoria(efeito_melhoria), prob_perder_item(prob_perda)
        , num_itens(0), num_engenheiros(0), periodo_operacao(periodo_opera), tics_ate_novo_item(periodo_opera)
        , capacidade(capacidade_itens), itens_que_aceita(itens_q_aceita), itens_que_envia(itens_q_envia), plista_items(nullptr) {

    coor_posicoes_vizinhas = {
                                    {'0', {linha, coluna} },
                                    {'c', {linha-1, coluna} },
                                    {'b', {linha+1, coluna} },
                                    {'e', {linha, coluna-1} },
                                    {'d', {linha, coluna+1} },
                                };
}

Maquina::~Maquina() {
    for (int i=0; i<num_itens; ++i) {
        delete plista_items[i];
    }
    delete[] plista_items;
}

Maquina * Maquina::criaMaquinaNaFabrica(char simbolo_maq, int pos_fab_linha, int pos_fab_coluna, char direcao_saida) {

    switch (simbolo_maq) {
        case 's':
            return new Silo(pos_fab_linha, pos_fab_coluna, direcao_saida);
        case 'p':
            return new Perfuradora(pos_fab_linha, pos_fab_coluna, direcao_saida);
        case 'r':
            return new Refinaria(pos_fab_linha, pos_fab_coluna, direcao_saida);
        case 'o':
            return new Oficina(pos_fab_linha, pos_fab_coluna, direcao_saida);
        case 't':
            return new Transportador(pos_fab_linha, pos_fab_coluna, direcao_saida);
        case 'l':
            return new Lancador(pos_fab_linha, pos_fab_coluna, direcao_saida);
        default:
            return nullptr;
    }
}


string Maquina::opera(Fabrica& fabrica_ref) {

    //aqui processo todas as funcoes comuns a todas as maquinas (metodo é invocado nas classes derivadas)
    ostringstream output;
    string coordABC = obtemPosicaoABC();

    //PERDE ITEM? ------------------------------------------------------------------------------------------------------
    string designacaoItemPerdido = perdeItem();
    if (!designacaoItemPerdido.empty()){
        output << designacao_maquina << " em " << coordABC << ": perdeu item " << designacaoItemPerdido << endl;
    }

    //TRANSFERE ITEM ---------------------------------------------------------------------------------------------------
    //tem item para entregar?

    Item* pitem = obtemPtrPrimeiroItem();
    if (pitem == nullptr || !itemNaLista(pitem, itens_que_envia)) {
        return output.str();
    }

    //ja foi movido no instante atual? return
    if (pitem->obtemInstanteUltimaMovimentacao() == fabrica_ref.obtemInstante()) {
        return output.str();
    }

    //se tem item para entregar
    Maquina* pvizinha = obtemPtrMaquinaVizinha(fabrica_ref);
    //tem maq vizinha?
    if (pvizinha == nullptr) {
        //output << "Maquina em " << coordABC << ": sem vizinha na posicao de saida para entregar item" << endl;
        return output.str();
    }


    string designacao_item = pitem->obtemDesignacao();
    int instante_anterior = pitem->obtemInstanteUltimaMovimentacao();

    //etiqueta no item que vai ser movimentado -> TEM QUE SER AQUI PORQUE PODE SER APAGADO NA OFICINA
    pitem->guardInstanteUltimaMovimentacao( fabrica_ref.obtemInstante() );

    //ela aceita?
    if (!pvizinha->recebePtrItem( pitem ) ) {
        pitem->guardInstanteUltimaMovimentacao(instante_anterior);
        output << designacao_maquina << " em " << coordABC << ": vizinha rejeitou receber ";
        output << pitem->obtemDesignacao() << endl;
        return output.str();
    }


    //se tudo ok, encontrou vizinha que aceitou item, por isso tira da sua lista o ponteiro do item
    this->removePtrPrimeiroItem(); //remove da sua lista
    output << designacao_maquina << " em " << coordABC << ": entregou " << designacao_item;
    output << " 'a sua vizinha" << endl;

    return output.str();//----fim
}


string Maquina::obtemPosicaoABC() const {
    auto [pos_linha, pos_coluna] = Maquina::obtemCoordPosFabrica();
    return Tradutor::traduzCood2ABC(pos_linha,pos_coluna);
}

pair<int, int> Maquina::obtemCoordPosFabrica() const {
    return coor_posicoes_vizinhas.at('0');
}

bool Maquina::estaProntaParaTratarItem() {

    tics_ate_novo_item--;

    if (tics_ate_novo_item > 0) {
        return false;
    }

    tics_ate_novo_item = periodo_operacao;
    return true;
}

bool Maquina::investimentoMelhoria() {
    if (prob_perder_item == 0) {
        return false;
    }
    prob_perder_item = prob_perder_item < efeito_melhoria ? 0 : prob_perder_item - efeito_melhoria;
    return true;
}

Maquina* Maquina::obtemPtrMaquinaVizinha(Fabrica &fabrica_ref) const {

    auto [l2,c2] = coor_posicoes_vizinhas.at(direcao_saida);
    if (l2 < 0 || l2 >= fabrica_ref.obtemNumLinhas()|| c2 < 0 || c2 >= fabrica_ref.obtemNumColunas()){
        return nullptr; //posicao invalida
    }

    return fabrica_ref.obtemPosicao(l2,c2).obtemPtrMaquina();

}

string Maquina::obtemInfo() const {
    ostringstream output;
    output << "[" << simbolo_maquina << "] " << designacao_maquina << endl;
    return output.str();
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

bool Maquina::itemNaLista(Item*& pitem, string lista_simbolos_items) {
    for (char& simbolo_map : lista_simbolos_items ) {
        if (pitem->obtemSimbolo() == simbolo_map) {
            return true;
        }
    }
    return false;
}

bool Maquina::recebePtrItem(Item* pitem) {

    if (pitem == nullptr || num_itens == capacidade || !itemNaLista(pitem, itens_que_aceita) ) {
        return false;
    }

    adicionaPtrItem(pitem);
    return true;
}

void Maquina::trocaItem(Item *pitem_novo, int idx_posicao_lista) {
    delete plista_items[idx_posicao_lista];
    plista_items[idx_posicao_lista] = pitem_novo;
}

void Maquina::adicionaPtrItem(Item *pitem) {

    Item** tmp = new Item*[num_itens+1];
    for (int i=0; i < num_itens; ++i) { //se num_itens=0 nem entra
        tmp[i] = plista_items[i];
    }

    tmp[num_itens] = pitem;
    delete[] plista_items;
    plista_items = tmp;
    num_itens++;
}


string Maquina::perdeItem() {
    if (num_itens == 0 || plista_items == nullptr || Random::getRandom(100) > prob_perder_item) {
        return "";
    }
    Item* pitem = plista_items[0];
    string designacao_item = pitem->obtemDesignacao();
    removePtrPrimeiroItem();
    delete pitem;
    return designacao_item;
}

string Maquina::listaItems() const {
    string output_str = "";
    for (int i=0; i<num_itens; ++i) {
        output_str += plista_items[i]->obtemSimbolo();
    }
    return output_str;
}

void Maquina::defineSimbolo(char novo_simbolo) {
    simbolo_maquina = novo_simbolo;
}

void Maquina::defineDirecao(char dir) {
    direcao_saida = dir;
}

void Maquina::definePeriodoOperacao(int novo_periodo) {
    periodo_operacao = novo_periodo;
}

void Maquina::adiciona1Engenheiro()         { ++num_engenheiros;            }
void Maquina::remove1Engenheiro()           { --num_engenheiros;            }
int Maquina::obtemNumEngenheiros() const    { return num_engenheiros;       }
char Maquina::obtemDirecao() const          { return direcao_saida;         }
int Maquina::obtemCustoCompra() const       { return custo_compra;          }
int Maquina::obtemCustoMelhoria() const     { return custo_melhoria;        }
int Maquina::obtemCapacidade() const        { return capacidade;            }
int Maquina::obtemPeriodoOperacao() const   { return periodo_operacao;      }
int Maquina::obtemNumItensTotal() const     { return num_itens;             }
char Maquina::obtemSimbolo() const          { return simbolo_maquina;       }
string Maquina::obtemDesignacao() const     { return designacao_maquina;  }