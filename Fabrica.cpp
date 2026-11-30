//
// Created by miguel on 18/10/2026.
//

#include "Fabrica.h"

#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

#include "auxiliares/Random.h"
#include "auxiliares/Tradutor.h"
#include "terrenos/Cratera.h"
#include "terrenos/DepositoFerro.h"
#include "terrenos/DepositoGelo.h"
#include "terrenos/DepositoSilicio.h"
#include "terrenos/Solo.h"


Fabrica::Fabrica(int numero_linhas, int numero_colunas)
    : num_linhas(numero_linhas), num_colunas(numero_colunas), instante(0), num_maquinas(0), num_engenheiros(0) {

    if (numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de linhas fora do intervalo de valores válidos");
    }
    if (numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de colunas fora do intervalo de valores válidos");
    }

    if (numero_linhas*numero_colunas < num_min_posicoes) {
        throw invalid_argument("Construtor da classe Fabrica --> Número de posições geradas inferior à quantidade de depositos + crateras");
    };

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    int l, c;
    vector<vector<char>> mapa = vector(num_linhas, vector(num_colunas, ' '));

    for (const auto& terreno : terrenos_tipo2numero) {
        for (int i=0; i < terreno.second; ++i) {
            while (true) {
                l = Random::getRandom(num_linhas-1);
                c = Random::getRandom(num_colunas-1);
                if (mapa[l][c] == ' ') {
                    mapa[l][c] = terreno.first; //simbolo
                    break;
                }
            }
        }
    }

    //CRIA AS POSIÇOES E DEVOLVE ERRO EM CASO DE FALHA -> ainda tem memory leak? questionar prof *****
    if (!criaPosicoesFabrica(mapa)) {
        throw invalid_argument("Construtor da classe Fabrica --> Falha ao criar a fabrica");
    };

}


Fabrica::Fabrica(const string&  nome_ficheiro_txt)
    : num_linhas(0), num_colunas(0), instante(0), num_maquinas(0), num_engenheiros(0) {

    ifstream fs;

    int numero_linhas_declaradas;
    int numero_colunas_declaradas;

    fs.open(nome_ficheiro_txt);

    if (!fs.good())
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao tentar abrir o ficheiro do mapa de fabrica");

    fs >> numero_linhas_declaradas;
    if (!fs || numero_linhas_declaradas < 1 || numero_linhas_declaradas > Settings::fabrica_max_linhas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o numero de linhas declaradas e' invalido");

    fs >> numero_colunas_declaradas;
    if (!fs || numero_colunas_declaradas < 1 || numero_colunas_declaradas > Settings::fabrica_max_colunas)
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o numero de colunas declaradas e' invalido");


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    num_linhas = numero_linhas_declaradas;
    num_colunas = numero_colunas_declaradas;


    vector<vector<char>> mapa = vector(num_linhas, vector(num_colunas, ' '));

    string linha_de_texto;
    for (int l=0; l<numero_linhas_declaradas; ++l) {

        fs >> linha_de_texto;

        if (!fs) {
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o mapa de fabrica tem menos linhas que as declaradas");
        }

        if ((int)linha_de_texto.length() != numero_colunas_declaradas) {
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: numero de colunas lidas diferente das declaradas");
        }

        char simbolo_lido = 0;
        for (int c=0; c<numero_colunas_declaradas; ++c) {
            simbolo_lido = linha_de_texto.at(c);
            if (simbolo_lido!='.' && terrenos_tipo2numero.find(simbolo_lido) == terrenos_tipo2numero.end()) {
                throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: carater invalido no mapa");
            }
            mapa[l][c] = linha_de_texto.at(c);
        }
    }

    fs >> linha_de_texto;
    if (fs){
        throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: mapa de fabrica tem mais linhas que as declaradas");
    }

    fs.close();


    //CRIA AS POSIÇOES E DEVOLVE ERRO EM CASO DE FALHA -> ainda tem memory leak? questionar prof *****
    if (!criaPosicoesFabrica(mapa)) {
        throw invalid_argument("Construtor da classe Fabrica --> Falha ao criar a fabrica");
    };

}


bool Fabrica::criaPosicoesFabrica(const vector<vector<char>> &mapa) {

    posicoes = vector<vector<PosicaoFabrica>>(num_linhas, vector<PosicaoFabrica>(num_colunas));

    for (int l = 0; l < num_linhas; ++l) {
        for (int c = 0; c < num_colunas; ++c) {
            Terreno* pterr = criaTerrenoPorSimbolo(mapa[l][c]);
            if ( !posicoes[l][c].atribuiTerreno(pterr) ) {
                return false;
            };
        }
    }
    return true;

}


Terreno* Fabrica::criaTerrenoPorSimbolo(char simbolo) {
    switch (simbolo) {
        case ' ':
        case '.':
            return new Solo();
        case '#':
            return new Cratera();
        case '%':
            return new DepositoFerro();
        case '$':
            return new DepositoSilicio();
        case '~':
            return new DepositoGelo();
        default:
            return nullptr;
    }
}


string Fabrica::avancaInstante() {

    ostringstream output;

    instante++;
    output << "Instante: " << instante << endl;

    //PRIMEIRO: AS MAQUINAS OPERAM INDIVIDUALMENTE -> LOOP POR TODAS MAQUINAS NAS POSICOES
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c) {
            //maquina na posicao
            Maquina* pmaqA = posicoes[l][c].obtemPtrMaquina();
            if (pmaqA == nullptr) {
                continue;
            }
            string ocorrencias = pmaqA->opera();
            if (!ocorrencias.empty()) {
                output << ocorrencias <<endl;
            }
        }
    }

    //SEGUNDO: AS MAQUINAS FAZEM TROCAS COM VIZINHAS
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c) {
            //maquina na posicao
            Maquina* pmaqA = posicoes[l][c].obtemPtrMaquina();
            if (pmaqA == nullptr) {
                continue;
            }

            int nlB=-1;
            int ncB=-1;
            switch(pmaqA->obtemDirecao()) {
                case 'c':
                    nlB = l-1;
                    ncB = c;
                    break;
                case 'b':
                    nlB = l+1;
                    ncB = c;
                    break;
                case 'e':
                    nlB = l;
                    ncB = c-1;
                    break;
                case 'd':
                    nlB = l;
                    ncB = c+1;
                    break;
                default:
                    break;
            }

            if (nlB < 0 || nlB >= num_linhas || ncB < 0 || ncB >= num_colunas){
                continue;
            }

            Maquina* pmaqB = posicoes[nlB][ncB].obtemPtrMaquina();
            if (pmaqB == nullptr) {
                continue;
            }

            Item* pitem = pmaqA->obtemPtrPrimeiroItem();
            if (pitem == nullptr){ continue; }

            if (pmaqB->recebePtrItem(pitem)) {
                pmaqA->removePtrPrimeiroItem();
            }

        }
    }

    //TERCEIRO: VERIFICA OS DEPOSITOS ESGOTADOS E CONVERTE-OS SE FOR O CASO
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c) {
            Terreno* pterreno = posicoes[l][c].obtemPtrTerreno();
            if ( pterreno == nullptr || !pterreno->estaEsgotado() ) {
                continue;
            }

            //deposito esgotado
            string coordABC = Tradutor::traduzCood2ABC(l,c);
            output << pterreno->obtemDesignacao() << " esgotado em " << coordABC << endl; ;

            posicoes[l][c].atribuiTerreno(new Solo());
        }
    }

    return output.str();
}

string Fabrica::obtemMapaTerrenos() const{
    ostringstream output;
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c){
            Terreno* pterreno = posicoes[l][c].obtemPtrTerreno();
            output << (pterreno == nullptr ? '?' : pterreno->obtemSimbolo());
        }
        output << endl;
    }
    return output.str();
}

string Fabrica::obtemMapaMaquinas() const{
    ostringstream output;
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c){
            Maquina* pmaquina = posicoes[l][c].obtemPtrMaquina();
            output << (pmaquina == nullptr ? '?' : pmaquina->obtemSimbolo());
        }
        output << endl;
    }
    return output.str();
}

string Fabrica::obtemMapaItens() const{
    ostringstream output;
    for (int l=0; l<num_linhas; ++l) {
        for (int c=0; c<num_colunas; ++c){
            Maquina* pmaquina = posicoes[l][c].obtemPtrMaquina();
            if (pmaquina == nullptr) { continue; }
            Item* pitem = pmaquina->obtemPtrPrimeiroItem();
            output << (pitem == nullptr ? '?' : pitem->obtemSimbolo());
        }
        output << endl;
    }
    return output.str();
}


string Fabrica::obtemInfoCompletaPosicao(int linha, int coluna) {

    Terreno* pterreno = posicoes[linha][coluna].obtemPtrTerreno();
    Maquina* pmaquina = posicoes[linha][coluna].obtemPtrMaquina();

    if (pterreno == nullptr ) {
        return "N/A";
    }

    string info_terreno = posicoes[linha][coluna].obtemPtrTerreno()->obtemInfo();

    if (pmaquina == nullptr) {
        return info_terreno;
    }

    string info_maquina = posicoes[linha][coluna].obtemPtrMaquina()->obtemInfo();
    return info_terreno + info_maquina;
}


string Fabrica::resumoUltimoInstante() const {
    ostringstream output;
    output<<"Sou texto hardcoded na Fabrica"<<endl;
    output<<"Aconteceram acontecimentos"<<endl;
    output<<"Ocorreu uma ocorrencia"<<endl;
    return output.str();
}


int Fabrica::compraMaquina(Maquina *pmaquina, int linha, int coluna) {
    if ( saldo_creditos < pmaquina->obtemCustoCompra() )                { return 1; } //falta saldo
    if ( posicoes[linha][coluna].obtemPtrMaquina() != nullptr )         { return 2; } //maquina ja existe
    if ( !posicoes[linha][coluna].obtemPtrTerreno()->aceitaMaquinas() ) { return 3; } //terreno invalido

    if ( !posicoes[linha][coluna].atribuiMaquina(pmaquina) )            { return 4; } //erro na atribuiçao de maquina

    saldo_creditos -= pmaquina->obtemCustoCompra();
    num_maquinas++;
    return 0;
}


bool Fabrica::vendeMaquina(int linha, int coluna) {

    Maquina* pmaquina = posicoes[linha][coluna].obtemPtrMaquina();
    if (pmaquina == nullptr) { return false; }

    int custo_de_compra = pmaquina->obtemCustoCompra();
    if (custo_de_compra < 0) { return false; }

    posicoes[linha][coluna].removeMaquina();
    saldo_creditos += custo_de_compra / 2;
    num_maquinas--;
    return true;
}


bool Fabrica::rodaMaquina(char direcao, int linha, int coluna) {

    Maquina* pmaquina = posicoes[linha][coluna].obtemPtrMaquina();
    if (pmaquina == nullptr) { return false; } //podia ver se é lancador mas e' indiferente

    pmaquina->defineDirecao(direcao);
    return true;
}


bool Fabrica::obtemTerrenoAceitaMaquinas(int linha, int coluna) {
    return posicoes[linha][coluna].obtemPtrTerreno()->aceitaMaquinas();
}


int Fabrica::obtemNumLinhas() const         { return num_linhas; }
int Fabrica::obtemNumColunas() const        { return num_colunas; }
int Fabrica::obtemNumCreditos() const       { return saldo_creditos; }
int Fabrica::obtemInstante() const          { return instante; }
int Fabrica::obtemNumMaquinas() const       { return num_maquinas; }
int Fabrica::obtemNumEngenheiros() const    { return num_engenheiros; }






