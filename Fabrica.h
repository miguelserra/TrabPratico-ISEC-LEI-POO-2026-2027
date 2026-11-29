//
// Created by miguel on 18/10/2026.
//

#ifndef FABRICA_NOVO_H
#define FABRICA_NOVO_H

#include <map>
#include <string>
#include <vector>

#include "terrenos/Terreno.h"
#include "Settings.h"
#include "terrenos/Cratera.h"
#include "terrenos/Deposito.h"
#include "terrenos/Solo.h"


using namespace std;

class Fabrica {

public:

    Fabrica(int numero_linhas, int numero_colunas);
    Fabrica(const string& nome_ficheiro_txt);
    ~Fabrica();
    //void limpaPosicoes();


    string avancaInstante();
    string obtemTerrenosString() const;
    string obtemInfoCompletaPosicao(int linha, int coluna);
    string obtemLPosicao(int linha, int coluna, int n);
    string resumoUltimoInstante() const;
    int compraMaquina(Maquina* pmaquina, int linha, int coluna);
    bool vendeMaquina(int linha, int coluna);
    bool rodaMaquina(char direcao, int linha, int coluna);
    int obtemNumLinhas() const;
    int obtemNumColunas() const;
    int obtemNumCreditos() const;
    int obtemInstante() const;
    int obtemNumMaquinas() const;
    int obtemNumEngenheiros() const;
    char obtemTipoTerrenoPosicao(int linha, int coluna);


private:
    bool criaPosicoesFabrica(const vector<vector<char>>& mapa);
    Terreno* criaTerreno(char simbolo);

private:
    int num_linhas;
    int num_colunas;
    int instante;
    int num_maquinas;
    int num_engenheiros;

    vector<vector<Terreno*>> pposicoes;

    int saldo_creditos = Settings::fabrica_creditos_iniciais;
    int num_min_posicoes = Settings::fabrica_num_crateras + Settings::fabrica_num_depositos_ferro
                            + Settings::fabrica_num_depositos_gelo + Settings::fabrica_num_depositos_silicio;

    inline static const map<char, int> terrenos_tipo2numero {
        {'#', Settings::fabrica_num_crateras},
        {'%', Settings::fabrica_num_depositos_ferro},
        {'$', Settings::fabrica_num_depositos_silicio},
        {'~', Settings::fabrica_num_depositos_gelo},
    };
};


#endif //FABRICA_NOVO_H
