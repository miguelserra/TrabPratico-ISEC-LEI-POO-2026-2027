//
// Created by miguel on 18/10/2026.
//

#include "Fabrica.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "func_auxiliares/Random.h"
#include "Settings.h"


Fabrica::Fabrica()
        : num_linhas(0), num_colunas(0), num_creditos(Settings::fabrica_creditos_iniciais),
          instante(0), num_maquinas(0), num_engenheiros(0), pposicoes(nullptr) {}


Fabrica::Fabrica(int numero_linhas, int numero_colunas){

    if (numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de linhas fora do intervalo de valores válidos");
    }
    if (numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de colunas fora do intervalo de valores válidos");
    }

    int num_min_posicoes = Settings::fabrica_num_crateras + Settings::fabrica_num_depositos_ferro
                            + Settings::fabrica_num_depositos_gelo + Settings::fabrica_num_depositos_silicio;

    if (numero_linhas*numero_colunas < num_min_posicoes) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de posições geradas inferior à quantidade de depositos + crateras");
    };

    //limpaPosicoes();
    num_linhas = numero_linhas;
    num_colunas = numero_colunas;
    criaPosicoesFabrica();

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
                if (pposicoes[nl][nc].obtemTipoTerreno() == ' ') {
                    pposicoes[nl][nc].redefineTipoTerreno(tipo_terreno[tt]);
                    break;
                }
            }
        }
    }

}



Fabrica::Fabrica(string nome_ficheiro_txt){

    ifstream fs;
    //limpaPosicoes();

    int numero_linhas_declaradas;
    int numero_colunas_declaradas;

    fs.open(nome_ficheiro_txt);

    if (!fs.good())
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao tentar abrir o ficheiro da fabrica");

    fs >> numero_linhas_declaradas;
    if (!fs || numero_linhas_declaradas < 1 || numero_linhas_declaradas > Settings::fabrica_max_linhas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o número de linhas declaradas é inválido");

    fs >> numero_colunas_declaradas;
    if (!fs || numero_colunas_declaradas < 1 || numero_colunas_declaradas > Settings::fabrica_max_colunas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o número de colunas declaradas é inválido");


    criaPosicoesFabrica();

    string linha_de_texto;
    for (int nl=0; nl<numero_linhas_declaradas; ++nl) {

        fs >> linha_de_texto;

        if (!fs)
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o mapa de fábrica tem menos linhas que as declaradas");

        if ((int)linha_de_texto.length() != numero_colunas_declaradas)
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: número de colunas lidas diferente das declaradas");

        for (int nc=0; nc<numero_colunas_declaradas; ++nc) {
            if (!pposicoes[nl][nc].redefineTipoTerreno(linha_de_texto.at(nc)))
                throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: carater inválido no mapa");
        }

    }

    fs >> linha_de_texto;
    if (fs)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: mapa de fábrica tem mais linhas que as declaradas");


    fs.close();

    num_linhas = numero_linhas_declaradas;
    num_colunas = numero_colunas_declaradas;

}

/*
void Fabrica::limpaPosicoes() {
    for (int l = 0; l < Settings::fabrica_max_linhas; ++l)
        for (int c = 0; c < Settings::fabrica_max_colunas; ++c)
            pposicoes[l][c].redefineTipoTerreno(' ');
}
*/

void Fabrica::criaPosicoesFabrica() {
    pposicoes = new PosicaoFabrica*[num_linhas];
    for (int i=0; i<num_linhas; ++i) {
        pposicoes[i] = new PosicaoFabrica[num_colunas];
    }
}


string Fabrica::obtemTerrenosString() const{

    ostringstream output;

    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc)
            output << pposicoes[nl][nc].obtemTipoTerreno();
        output << endl;
    }

    return output.str();
}

string Fabrica::obtemInfoCompletaPosicao(int linha, int coluna) {
    return pposicoes[linha][coluna].obtemInfoCompleta();
}

int Fabrica::obtemNumLinhas() const {
    return num_linhas;
}

int Fabrica::obtemNumColunas() const { return num_colunas; }

int Fabrica::obtemNumCreditos() const { return num_creditos; }

int Fabrica::obtemInstante() const { return instante; }

int Fabrica::obtemNumMaquinas() const { return num_maquinas; }

int Fabrica::obtemNumEngenheiros() const { return num_engenheiros; }

string Fabrica::resumoUltimoInstante() const {
    ostringstream output;
    output<<"Sou texto hardcoded na Fabrica"<<endl;
    output<<"Aconteceram acontecimentos"<<endl;
    output<<"Ocorreu uma ocorrencia"<<endl;
    return output.str();
}



