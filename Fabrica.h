//
// Created by miguel on 18/10/2026.
//

#ifndef FABRICA_NOVO_H
#define FABRICA_NOVO_H

#include <string>
#include <vector>

#include "PosicaoFabrica.h"

using namespace std;

class Fabrica {

public:

    Fabrica(int numero_linhas, int numero_colunas);
    Fabrica(string nome_ficheiro_txt);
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
    Fabrica();
    void criaPosicoesFabrica();

private:
    int num_linhas;
    int num_colunas;
    int saldo_creditos;
    int instante;
    int num_maquinas;
    int num_engenheiros;
    PosicaoFabrica** pposicoes;
    //vector<vector<PosicaoFabrica*>> pposicoes;

};


#endif //FABRICA_NOVO_H
