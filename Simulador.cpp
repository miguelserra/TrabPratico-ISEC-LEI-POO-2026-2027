//
// Created by miguel on 18/10/2026.
//

#include "Simulador.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "func_auxiliares/Random.h"
#include "Settings.h"


Simulador::Simulador()
        : fabrica_criada(false), num_linhas(Settings::fabrica_max_linhas), num_colunas(Settings::fabrica_max_colunas)
        , num_creditos(Settings::fabrica_creditos_iniciais), instante(0), num_maquinas(0), num_engenheiros(0) {
}

int Simulador::criaFabrica(int numero_linhas, int numero_colunas){

    if (numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas)
        return 1;

    if (numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas)
        return 2;

    int num_min_posicoes = Settings::fabrica_num_crateras + Settings::fabrica_num_depositos_ferro
                            + Settings::fabrica_num_depositos_gelo + Settings::fabrica_num_depositos_silicio;

    if (numero_linhas*numero_colunas < num_min_posicoes)
        return 3;

    limpaPosicoes();
    num_linhas = numero_linhas;
    num_colunas = numero_colunas;

    char tipo_terreno[] = {'#', '%','$','~'};
    int num_terrenos[] = {
        Settings::fabrica_num_crateras,
        Settings::fabrica_num_depositos_ferro,
        Settings::fabrica_num_depositos_silicio,
        Settings::fabrica_num_depositos_gelo
    };

    int nl, nc;

    for (int tt=0; tt<4; tt++) {
        for (int i=0; i < num_terrenos[tt]; ++i) {
            while (true) {
                nl = Random::getRandom(num_linhas-1);
                nc = Random::getRandom(num_colunas-1);
                if (posicoes[nl][nc].obtemTipoTerreno() == ' ') {
                    posicoes[nl][nc].redefineTipoTerreno(tipo_terreno[tt]);
                    break;
                }
            }
        }
    }

    fabrica_criada = true;
    return 0;
}

int Simulador::carregaFabrica(string nome_ficheiro_txt){

    ifstream fs;
    limpaPosicoes();

    int numero_linhas_declaradas;
    int numero_colunas_declaradas;

    fs.open(nome_ficheiro_txt);

    if (!fs.good())
        return 1;

    fs >> numero_linhas_declaradas;
    if (!fs || numero_linhas_declaradas < 1 || numero_linhas_declaradas > Settings::fabrica_max_linhas)
        return 2;

    fs >> numero_colunas_declaradas;
    if (!fs || numero_colunas_declaradas < 1 || numero_colunas_declaradas > Settings::fabrica_max_colunas)
        return 3;

    string linha_de_texto;
    for (int nl=0; nl<numero_linhas_declaradas; ++nl) {

        fs >> linha_de_texto;

        if (!fs)
            return 4;

        if ((int)linha_de_texto.length() != numero_colunas_declaradas)
            return 5;

        for (int nc=0; nc<numero_colunas_declaradas; ++nc) {
            if (!posicoes[nl][nc].redefineTipoTerreno(linha_de_texto.at(nc)))
                return 6;
        }

    }

    fs >> linha_de_texto;
    if (fs)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: mapa de fábrica tem mais linhas que as declaradas");


    fs.close();

    num_linhas = numero_linhas_declaradas;
    num_colunas = numero_colunas_declaradas;
    fabrica_criada = true;

    return 0;
}

void Simulador::limpaPosicoes() {
    for (int l = 0; l < Settings::fabrica_max_linhas; ++l)
        for (int c = 0; c < Settings::fabrica_max_colunas; ++c)
            posicoes[l][c].redefineTipoTerreno(' ');
}


string Simulador::obtemTerrenosString() const{

    ostringstream output;

    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc)
            output << posicoes[nl][nc].obtemTipoTerreno();
        output << endl;
    }

    return output.str();
}

string Simulador::obtemInfoCompletaPosicao(int linha, int coluna) {
    return posicoes[linha][coluna].obtemInfoCompleta();
}

bool Simulador::existeFabrica() const { return fabrica_criada; }

int Simulador::obtemNumLinhas() const { return num_linhas; }

int Simulador::obtemNumColunas() const { return num_colunas; }

int Simulador::obtemNumCreditos() const { return num_creditos; }

int Simulador::obtemInstante() const { return instante; }

int Simulador::obtemNumMaquinas() const { return num_maquinas; }

int Simulador::obtemNumEngenheiros() const { return num_engenheiros; }

string Simulador::resumoUltimoInstante() const {
    ostringstream output;
    output<<"Sou texto hardcoded na Fabrica"<<endl;
    output<<"Aconteceram acontecimentos"<<endl;
    output<<"Ocorreu uma ocorrencia"<<endl;
    return output.str();
}



