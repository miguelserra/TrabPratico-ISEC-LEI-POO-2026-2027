//
// Created by miguel on 18/10/2026.
//

#include "Fabrica.h"

#include <ctime>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Random.h"
#include "Settings.h"


Fabrica::Fabrica(int numero_linhas, int numero_colunas)
        : num_linhas(numero_linhas), num_colunas(numero_colunas), num_creditos(Settings::fabrica_creditos_iniciais)
        , instante(0), num_maquinas(0), num_engenheiros(0) {

    if (numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas)
        throw std::invalid_argument("Construtor da classe Fabrica --> Número de linhas fora do intervalo de valores válidos.");

    if (numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas)
        throw std::invalid_argument("Construtor da classe Fabrica --> Número de colunas fora do intervalo de valores válidos.");

    int num_min_posicoes = Settings::fabrica_num_crateras + Settings::fabrica_num_depositos_ferro
                            + Settings::fabrica_num_depositos_gelo + Settings::fabrica_num_depositos_silicio;

    if (numero_linhas*numero_colunas < num_min_posicoes)
        throw std::invalid_argument("Construtor da classe Fabrica --> Número de posições geradas inferior à quantidade de depositos + crateras.");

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
                nl = Random::getRandom(num_linhas);
                nc = Random::getRandom(num_colunas);
                if (posicoes[nl][nc].obtemTipoTerreno() == ' ') {
                    posicoes[nl][nc].redefineTipoTerreno(tipo_terreno[tt]);
                    break;
                }
            }
        }
    }

}

Fabrica::Fabrica(string nome_ficheiro_txt)
        : num_linhas(0), num_colunas(0), num_creditos(Settings::fabrica_creditos_iniciais)
        , instante(0), num_maquinas(0), num_engenheiros(0) {

    ifstream fs;

    int numero_linhas_declaradas;
    int numero_colunas_declaradas;

    fs.open(nome_ficheiro_txt);

    if (!fs.good())
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao tentar abrir o ficheiro da fabrica.");

    fs >> numero_linhas_declaradas;
    if (!fs || numero_linhas_declaradas < 1 || numero_linhas_declaradas > Settings::fabrica_max_linhas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: número de linhas declaradas é inválido.");

    fs >> numero_colunas_declaradas;
    if (!fs || numero_colunas_declaradas < 1 || numero_colunas_declaradas > Settings::fabrica_max_colunas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: número de colunas declaradas é inválido.");


    string linha_de_texto;
    for (int nl=0; nl<numero_linhas_declaradas; ++nl) {

        fs >> linha_de_texto;

        if (!fs)
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: mapa de fábrica tem menos linhas que as declaradas");

        if ((int)linha_de_texto.length() != numero_colunas_declaradas)
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: número de colunas lidas diferente das declaradas");

        for (int nc=0; nc<numero_colunas_declaradas; ++nc) {
            if (!posicoes[nl][nc].redefineTipoTerreno(linha_de_texto.at(nc)))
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


string Fabrica::obtemTerrenosString() const{

    ostringstream output;

    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc)
            output << posicoes[nl][nc].obtemTipoTerreno();
        output << endl;
    }

    return output.str();
}

string Fabrica::obtemInfoPosicao(int linha, int coluna) {

    //if (linha < 0 || linha > num_linhas - 1 || coluna < 0 || linha > num_colunas - 1 )
      //  throw invalid_argument("")

    ostringstream output;

    //tipo de terreno
    switch(posicoes[linha][coluna].obtemTipoTerreno()) {
        case ' ':
            output << "[ ] Solo Desocupado" << endl;
            break;
        case '#':
            output << "[#] Cratera" << endl;
            break;
        case '%':
            output << "[%] Deposito Fe" << endl;
            break;
        case '$':
            output << "[$] Deposito Si" << endl;
            break;
        case '~':
            output << "[~] Deposito H2O" << endl;
            break;
    }

    //quandidade mat prima
    switch(posicoes[linha][coluna].obtemTipoTerreno()) {
        case ' ':
        case '#':
            output << "N/A" << endl;
            break;
        case '%':
        case '$':
        case '~':
            output << posicoes[linha][coluna].obtemQtdMateriaPrima() << endl;
            break;
    }

    return output.str();
}


int Fabrica::obtemNumLinhas() const {
    return num_linhas;
}

int Fabrica::obtemNumColunas() const {
    return num_colunas;
}

int Fabrica::obtemNumCreditos() const {
    return num_colunas;
}

int Fabrica::obtemInstante() const {
    return instante;
}

int Fabrica::obtemNumMaquinas() const {
    return num_maquinas;
}

int Fabrica::obtemNumEngenheiros() const {
    return num_engenheiros;
}

string Fabrica::resumoUltimoInstante() const {

    ostringstream output;

    output<<"Sou texto hardcoded na Fabrica"<<endl;
    output<<"Aconteceram acontecimentos"<<endl;
    output<<"Ocorreu uma ocorrencia"<<endl;

    return output.str();
}



