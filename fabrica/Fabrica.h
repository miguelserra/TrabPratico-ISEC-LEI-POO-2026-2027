//
// Created by miguel on 18/10/2026.
//

#ifndef FABRICA_NOVO_H
#define FABRICA_NOVO_H

#include <string>
#include <vector>
#include <map>
#include <set>

#include "../terrenos/Terreno.h"
#include "../engenheiros/Engenheiro.h"
#include "../Settings.h"
#include "PosicaoFabrica.h"


class Engenheiro;
using namespace std;

class Fabrica {

public:

    Fabrica(int numero_linhas, int numero_colunas);
    Fabrica(const string& nome_ficheiro_txt);
    Fabrica(const Fabrica& outro);
    ~Fabrica();

    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    string obtemMapaTerrenos() const;

    PosicaoFabrica& obtemPosicao(int linha, int coluna);
    string obtemInfoCompletaPosicao(int linha, int coluna) const;

    bool terrenoAceitaMaquinas(int linha, int coluna);
    int compraMaquina(Maquina* pmaquina);
    bool vendeMaquina(int linha, int coluna);
    bool rodaMaquina(char direcao, int linha, int coluna);
    int obtemNumMaquinas() const;

    bool contrataEngenheiro(Engenheiro *peng);
    int atribuiEngenheiro(int id_engenheiro, int linha, int coluna);
    pair<int,int> substituiPorIA(int id_engenheiro);
    int obtemNumEngenheiros() const;

    void engenheirosAbandonamFabrica();

    string avancaInstante();
    int obtemInstante() const;
    string resumoUltimoInstante() const;

    void adicionaCreditos(int quantia);
    int obtemNumCreditos() const;

    string obtemInfoCompleta() const;
    void contabilizaItemExportado(char simbolo_item);
    int obtemNumItensExportados() const;

private:
    bool criaPosicoesFabrica(const vector<vector<char>>& mapa);


private:
    vector<vector<PosicaoFabrica>> posicoes;
    int num_linhas;
    int num_colunas;
    int instante;
    int num_maquinas;
    int num_engenheiros;
    string outputs_ultimo_instante;

    set<PosicaoFabrica*> set_ptr_posicoes_com_maquina;
    map<int, Engenheiro*> map_ptr_engenheiros;
    map<char, int> map_qtds_itens_export{
        {'f', 0}, {'s', 0}, {'g', 0},{'p', 0}, {'i', 0}, {'a', 0},{'k', 0}
    };

    int saldo_creditos = Settings::fabrica_creditos_iniciais;
    int num_min_posicoes = Settings::fabrica_num_crateras + Settings::fabrica_num_depositos_ferro
                            + Settings::fabrica_num_depositos_gelo + Settings::fabrica_num_depositos_silicio;

    inline static const int maquina_percentagem_venda = Settings::maquina_percentagem_venda;

    inline static const map<char, int> terrenos_tipo2numero {
        {'#', Settings::fabrica_num_crateras},
        {'%', Settings::fabrica_num_depositos_ferro},
        {'$', Settings::fabrica_num_depositos_silicio},
        {'~', Settings::fabrica_num_depositos_gelo},
    };
};


#endif //FABRICA_NOVO_H
