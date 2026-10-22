//
// Created by miguel on 18/10/2026.
//

#include "Ecra.h"
#include <sstream>



Ecra::Ecra(int n_linhas, int n_colunas) : tam_vert(n_linhas), tam_horiz(n_colunas){
    limpaBuffer();
}

void Ecra::desenhaRectangulo(int x_canto_sup_esq, int y_canto_sup_esq, int largura, int altura) {

    int i;
    int x1 = x_canto_sup_esq;
    int x2 = x_canto_sup_esq + largura - 1;
    int y1 = y_canto_sup_esq;
    int y2 = y_canto_sup_esq + altura - 1;

    if (x1 > x2) {
        int a = x2;
        x2 = x1;
        x1 = a;
    }

    if (y1 > y2) {
        int a = y2;
        y2 = y1;
        y1 = a;
    }

    if (x1 < 0) x1 = 0;
    if (x2 >= tam_horiz) x2 = tam_horiz-1;

    if (y1 < 0) y1 = 0;
    if (y2 >= tam_vert) y2 = tam_vert-1;

    buffer[x1][y1] = '+';
    buffer[x2][y1] = '+';
    buffer[x1][y2] = '+';
    buffer[x2][y2] = '+';

    for (i=x1+1; i<x2; ++i) {
        buffer[i][y1] = '-';
        buffer[i][y2] = '-';
    }

    for (i=y1+1; i<y2; ++i) {
        buffer[x1][i] = '|';
        buffer[x2][i] = '|';
    }

}

void Ecra::desenhaRegua(int x_letra_A, int y_letra_A, int num_caracteres, bool regua_horizontal) {

    if (num_caracteres < 0) num_caracteres *= -1;

    if (regua_horizontal)
        for (int i=0; i<num_caracteres; ++i)
            buffer[x_letra_A+i][y_letra_A] = (char)('A' + i);
    else
        for (int i=0; i<num_caracteres; ++i)
            buffer[x_letra_A][y_letra_A+i] = (char)('A' + i);
}

void Ecra::escreveTexto(int x_primeiro_char, int y_primeiro_char, string texto, bool texto_horizontal) {
    int i = 0;
    if (texto_horizontal)
        for (char letra : texto) {
            buffer[x_primeiro_char+i][y_primeiro_char] = letra;
            ++i;
        }
    else
        for (char letra : texto) {
            buffer[x_primeiro_char][y_primeiro_char+i] = letra;
            ++i;
        }
}

string Ecra::bufferParaString() const{

    int i,j;
    ostringstream output;

    for (j=0; j<tam_vert; ++j) {
        for (i=0; i<tam_horiz; ++i)
            output << buffer[i][j];
        output << endl;
    }

    return output.str();
}

void Ecra::limpaBuffer() {
    for (int i=0; i<tam_horiz; ++i)
        for (int j=0; j<tam_vert; ++j)
            buffer[i][j] = ' ';
}