//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_ECRA_H
#define PROJCLION_ECRA_H

#include <string>
#include "Settings.h"

using namespace std;

class Ecra {
public:
    Ecra(int n_linhas, int n_colunas);
    void desenhaRectangulo(int x_canto_sup_esq, int y_canto_sup_esq, int largura, int altura);
    void desenhaRegua(int x_letra_A, int y_letra_A, int num_caracteres, bool regua_horizontal);
    void escreveTexto(int x_primeiro_char, int y_primeiro_char, string texto, bool texto_horizontal = true);
    string bufferParaString() const;
    void limpaBuffer();
    void definePosicaoCursor(int x, int y);

private:
    void corrigeCoordenadas();

private:
    const static int TAMMAXHORIZ = Settings::ecra_max_colunas;
    const static int TAMMAXVERT = Settings::ecra_max_linhas;
    int tam_vert;
    int tam_horiz;
    int pos_x;
    int pos_y; // remover o coordenada do canto sup e insercao e chamar teste metodo antes
    char buffer[TAMMAXHORIZ][TAMMAXVERT];

};


#endif //PROJCLION_ECRA_H
