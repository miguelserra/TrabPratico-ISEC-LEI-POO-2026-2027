//
// Created by miguel on 18/10/2026.
//

#include "Ecra.h"

Ecra::Ecra() {
    for (int i=0; i<Ecra::TAMHORIZ; ++i)
        for (int j=0; j<Ecra::TAMVERT; ++j)
            buffer[i][j] = ' ';
};

bool Ecra::desenhaRectangulo(int x_insercao, int y_insercao, int largura, int altura) {

    int i;

    int x1 = x_insercao;
    int x2 = x_insercao + largura;
    int y1 = y_insercao;
    int y2 = y_insercao + altura;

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

    return true;
}

bool Ecra::desenhaRegua(int x_insercao, int y_insercao, int num_caracteres, bool dirHorizontal) {

    char letra = 'A';

    if (dirHorizontal)
        for (int i=0; i<num_caracteres; ++i)
            buffer[x_insercao+i][y_insercao] = letra + i;
    else
        for (int i=0; i<num_caracteres; ++i)
            buffer[x_insercao][y_insercao+i] = letra + i;

    return true;
}

bool Ecra::escreveTexto(int x_insercao, int y_insercao, string texto, bool dirHorizontal) {

    return true;
}

string Ecra::lerBuffer() {

    int i,j;
    ostringstream output;

    for (j=0; j<TAMVERT; ++j) {
        for (i=0; i<TAMHORIZ; ++i)
            output << buffer[i][j];
        output << endl;
    }

    return output.str();
}

bool Ecra::limparBuffer() {

    return true;
}