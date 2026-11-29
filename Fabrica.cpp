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

    int nl, nc;
    vector<vector<char>> mapa = vector(num_linhas, vector(num_colunas, ' '));

    for (const auto& terreno : terrenos_tipo2numero) {
        for (int i=0; i < terreno.second; ++i) {
            while (true) {
                nl = Random::getRandom(num_linhas-1);
                nc = Random::getRandom(num_colunas-1);
                if (mapa[nl][nc] == ' ') {
                    mapa[nl][nc] = terreno.first; //simbolo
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
    for (int nl=0; nl<numero_linhas_declaradas; ++nl) {

        fs >> linha_de_texto;

        if (!fs) {
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o mapa de fabrica tem menos linhas que as declaradas");
        }

        if ((int)linha_de_texto.length() != numero_colunas_declaradas) {
            throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: numero de colunas lidas diferente das declaradas");
        }

        char simbolo_lido = 0;
        for (int nc=0; nc<numero_colunas_declaradas; ++nc) {
            simbolo_lido = linha_de_texto.at(nc);
            if (simbolo_lido!='.' && terrenos_tipo2numero.find(simbolo_lido) == terrenos_tipo2numero.end()) {
                throw invalid_argument("Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: carater invalido no mapa");
            }
            mapa[nl][nc] = linha_de_texto.at(nc);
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


Fabrica::~Fabrica() {
    int nl, nc;
    for (nl = 0; nl < num_linhas; ++nl) {
        for (nc = 0; nc < num_colunas; ++nc) {
            delete pposicoes[nl][nc];
        }
    }
}


bool Fabrica::criaPosicoesFabrica(const vector<vector<char>> &mapa) {

    pposicoes = vector<vector<Terreno*>>(num_linhas, vector<Terreno*>(num_colunas, nullptr));

    int nl, nc;
    for (nl = 0; nl < num_linhas; ++nl) {
        for (nc = 0; nc < num_colunas; ++nc) {
            if ( ( pposicoes[nl][nc] = criaTerreno(mapa[nl][nc]) ) == nullptr) {return false; };
        }
    }
    return true;
}


Terreno* Fabrica::criaTerreno(char simbolo) {
    switch (simbolo) {
        case ' ':
        case '.':
            return new Solo();
        case '#':
            return new Cratera();
        case '%':
        case '$':
        case '~':
            return new Deposito(simbolo);
        default:
            return nullptr;
    }
}


string Fabrica::avancaInstante() {

    ostringstream output;

    instante++;
    output << "Instante: " << instante << endl;

    //PRIMEIRO: AS MAQUINAS OPERAM INDIVIDUALMENTE -> LOOP POR TODAS MAQUINAS NAS POSICOES
    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc) {
            //maquina na posicao
            Maquina* pmaqA = pposicoes[nl][nc]->obtemMaquinaInstalada();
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
    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc) {
            //maquina na posicao
            Maquina* pmaqA = pposicoes[nl][nc]->obtemMaquinaInstalada();
            if (pmaqA == nullptr) {
                continue;
            }

            int nlB=-1;
            int ncB=-1;
            switch(pmaqA->obtemDirecao()) {
                case 'c':
                    nlB = nl-1;
                    ncB = nc;
                    break;
                case 'b':
                    nlB = nl+1;
                    ncB = nc;
                    break;
                case 'e':
                    nlB = nl;
                    ncB = nc-1;
                    break;
                case 'd':
                    nlB = nl;
                    ncB = nc+1;
                    break;
                default:
                    break;
            }

            if (nlB < 0 || nlB >= num_linhas || ncB < 0 || ncB >= num_colunas){
                continue;
            }

            Maquina* pmaqB = pposicoes[nlB][ncB]->obtemMaquinaInstalada();
            if (pmaqB == nullptr) {
                continue;
            }

            Item* pitem = pmaqA->obtemPtrPrimeiroItem();
            if (pitem == nullptr){ continue; }

            if (pmaqB->recebePItem(pitem)) {
                pmaqA->removePtrPrimeiroItem();
            }

        }
    }

    //TERCEIRO: VERIFICA OS DEPOSITOS ESGOTADOS E CONVERTE-OS SE FOR O CASO
    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc) {
            //maquina na posicao
            Maquina* pmaqA = pposicoes[nl][nc]->obtemMaquinaInstalada();
            if (pmaqA == nullptr) {
                continue;
            }
            string ocorrencias = pmaqA->opera();
            if (!ocorrencias.empty()) {
                output << ocorrencias <<endl;
            }
        }
    }

    return output.str();
}

string Fabrica::obtemTerrenosString() const{
    ostringstream output;
    for (int nl=0; nl<num_linhas; ++nl) {
        for (int nc=0; nc<num_colunas; ++nc){
            output << pposicoes[nl][nc]->obtemSimboloTerreno();
        }
        output << endl;
    }
    return output.str();
}


string Fabrica::obtemInfoCompletaPosicao(int linha, int coluna) {
    return pposicoes[linha][coluna]->obtemInfoCompleta();
}


string Fabrica::obtemLPosicao(int linha, int coluna, int n) {

    ostringstream output;

    output << endl << "+---------+------------------+------------------+" << endl;
    output << "| Posicao | Tipo de Terreno  | Matéria Prima    |" << endl;
    output << "+---------+------------------+------------------+" << endl;

    bool existem_posicoes_validas = false;
    for (int i=-n; i<=n; ++i) {

        if (linha + i < 0 || linha + i > num_linhas - 1)
            continue;

        for (int j=-n; j<=n; ++j) {

            if (coluna + j < 0 || coluna + j > num_colunas - 1)
                continue;

            if (i==0 && j == 0) {
                output << "|   " << (char)('a'+linha+i) << (char)('a'+coluna+j) << setw(4) << left << " *";
            }else {
                output << "|   " << (char)('a'+linha+i) << setw(5) << left << (char)('a'+coluna+j);
            }

            istringstream iss_info_posicao(obtemInfoCompletaPosicao(linha+i, coluna+j));
            string linha_info_posicao;

            for (int k=0; k<2; ++k) {
                getline(iss_info_posicao, linha_info_posicao);
                output << "| " << setw(17) << left << linha_info_posicao;
            }

            output << "|" << endl;
            existem_posicoes_validas = true;
        }
    }

    if (!existem_posicoes_validas){
        output << "|" << setw(63) << right << "|" << endl;
        output << "|" << setw(62) <<"*** PESQUISA NAO DEVOLVEU POSICOES VALIDAS ***         " << "|" << endl;
        output << "|" << setw(63) << right << "|" << endl;
    }

    output << "+---------+------------------+------------------+" << endl;

    return output.str();
}


string Fabrica::resumoUltimoInstante() const {
    ostringstream output;
    output<<"Sou texto hardcoded na Fabrica"<<endl;
    output<<"Aconteceram acontecimentos"<<endl;
    output<<"Ocorreu uma ocorrencia"<<endl;
    return output.str();
}


int Fabrica::compraMaquina(Maquina *pmaquina, int linha, int coluna) {
    if (saldo_creditos - pmaquina->obtemCustoCompra() < 0)  { return 1; } //falta saldo
    if (!pposicoes[linha][coluna]->instalaMaquina(pmaquina)) { return 2; } //maquina ja existe
    saldo_creditos -= pmaquina->obtemCustoCompra();
    num_maquinas++;
    return 0;
}


bool Fabrica::vendeMaquina(int linha, int coluna) {
    int custo_de_compra = pposicoes[linha][coluna]->liquidaMaquinaInstalada();
    if (custo_de_compra < 0) { return false; }
    saldo_creditos += custo_de_compra / 2;
    num_maquinas--;
    return true;
}


bool Fabrica::rodaMaquina(char direcao, int linha, int coluna) {

    Maquina* pmaquina = pposicoes[linha][coluna]->obtemMaquinaInstalada();

    if (pmaquina == nullptr) { return false; } //podia ver se é lancador mas eh indiferente

    pmaquina->defineDirecao(direcao);

    return true;
}


char Fabrica::obtemTipoTerrenoPosicao(int linha, int coluna) {
    return pposicoes[linha][coluna]->obtemSimboloTerreno();
}


int Fabrica::obtemNumLinhas() const         { return num_linhas; }
int Fabrica::obtemNumColunas() const        { return num_colunas; }
int Fabrica::obtemNumCreditos() const       { return saldo_creditos; }
int Fabrica::obtemInstante() const          { return instante; }
int Fabrica::obtemNumMaquinas() const       { return num_maquinas; }
int Fabrica::obtemNumEngenheiros() const    { return num_engenheiros; }






