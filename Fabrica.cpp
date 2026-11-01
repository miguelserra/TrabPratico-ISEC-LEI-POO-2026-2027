//
// Created by miguel on 18/10/2026.
//

#include "Fabrica.h"

#include <ctime>
#include <cstdlib>
#include <stdexcept>
#include <sstream>
#include <string>
#include "Settings.h"


Fabrica::Fabrica(int numero_linhas, int numero_colunas)
        : tam_vert(numero_linhas), tam_horiz(numero_colunas), num_creditos(Settings::fabrica_creditos_iniciais) {

    validaInputAreaFabrica(numero_linhas, numero_colunas);

    char tipo_terreno[] = {'#', '%','$','~'};
    int num_terrenos[] = {
        Settings::fabrica_num_crateras,
        Settings::fabrica_num_depositos_ferro,
        Settings::fabrica_num_depositos_silicio,
        Settings::fabrica_num_depositos_gelo
    };

    int nl, nc;
    std::srand(std::time({}));

    for (int tt=0; tt<4; tt++) {
        for (int i=0; i < num_terrenos[tt]; ++i) {
            while (true) {
                nl = std::rand() % tam_vert;
                nc = std::rand() % tam_horiz;
                if (area[nl][nc].obtemTipoTerreno() == ' ') {
                    area[nl][nc].redefineTipoTerreno(tipo_terreno[tt]);
                    break;
                }
            }
        }
    }

}

Fabrica::Fabrica(string nome_ficheiro_txt) {

    //para ja usa nome do ficheiro como string com o mapa

    istringstream iss_ficheiro(nome_ficheiro_txt);

    int numero_linhas, numero_colunas;
    string string_primeira_linha;
    getline(iss_ficheiro, string_primeira_linha);
    istringstream iss_primeira_linha(string_primeira_linha);
    iss_primeira_linha >> numero_linhas;
    iss_primeira_linha >> numero_colunas;

    validaInputAreaFabrica(numero_linhas, numero_colunas);
    tam_vert = numero_linhas;
    tam_horiz = numero_colunas;

    string string_linha_mapa_fabrica;
    for (int nl=0; nl<numero_linhas; ++nl) {
        getline(iss_ficheiro, string_linha_mapa_fabrica);
        for (int nc=0; nc<numero_colunas; ++nc) {
            area[nl][nc].redefineTipoTerreno(string_linha_mapa_fabrica[nc]);
        }
    }
}


string Fabrica::obtemAreaFabrica() const{

    ostringstream output;

    for (int nl=0; nl<tam_vert; ++nl) {
        for (int nc=0; nc<tam_horiz; ++nc)
            output << area[nl][nc].obtemTipoTerreno();
        output << endl;
    }

    return output.str();
}

int Fabrica::obtemNumLinhas() const {
    return tam_vert;
}

int Fabrica::obtemNumColunas() const {
    return tam_horiz;
}


void Fabrica::validaInputAreaFabrica(int numero_linhas, int numero_colunas) {
    if (numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas)
        throw std::invalid_argument("Construtor da classe Fabrica --> Número de linhas fora do intervalo de valores válidos.");

    if (numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas)
        throw std::invalid_argument("Construtor da classe Fabrica --> Número de colunas fora do intervalo de valores válidos.");
}
