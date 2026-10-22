//
// Created by miguel on 18/10/2026.
//

#include "Ecra.h"
#include <sstream>



Ecra::Ecra(int numero_linhas, int numero_colunas) : tam_vert(numero_linhas), tam_horiz(numero_colunas), posicao_cursor_x(0), posicao_cursor_y(0){
    limpaBuffer();
}


Ecra::Ecra() : Ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas){}


void Ecra::definePosicaoCursor(int linha, int coluna) {
    posicao_cursor_x = coluna;
    posicao_cursor_y = linha;
    verificaCoordenadas(posicao_cursor_x, posicao_cursor_y);
}


void Ecra::verificaCoordenadas(int &x, int &y) {
    if (x < 0) x = 0;
    if (x >= tam_horiz) x = Settings::ecra_max_colunas - 1;
    if (y < 0) y = 0;
    if (y >= tam_vert) y = Settings::ecra_max_colunas - 1;
}


void Ecra::desenhaRectangulo(int largura, int altura) {

    int i;
    int x1 = posicao_cursor_x;
    int x2 = posicao_cursor_x + largura - 1;
    int y1 = posicao_cursor_y;
    int y2 = posicao_cursor_y + altura - 1;

    verificaCoordenadas(x2,y2);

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

void Ecra::desenhaRegua(int num_caracteres, bool regua_horizontal) {

    if (num_caracteres < 0) num_caracteres *= -1;

    if (regua_horizontal)
        for (int i=0; i<num_caracteres; ++i)
            buffer[posicao_cursor_x+i][posicao_cursor_y] = (char)('A' + i);
    else
        for (int i=0; i<num_caracteres; ++i)
            buffer[posicao_cursor_x][posicao_cursor_y+i] = (char)('A' + i);
}

void Ecra::escreveTexto(string texto, bool texto_horizontal) {
    int i = 0;
    if (texto_horizontal)
        for (char letra : texto) {
            buffer[posicao_cursor_x+i][posicao_cursor_y] = letra;
            ++i;
        }
    else
        for (char letra : texto) {
            buffer[posicao_cursor_x][posicao_cursor_y+i] = letra;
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