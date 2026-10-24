//
// Created by miguel on 18/10/2026.
//

#include "Ecra.h"
#include <sstream>
#include <stdexcept>


Ecra::Ecra(int numero_linhas, int numero_colunas)
        : tam_vert(numero_linhas), tam_horiz(numero_colunas), posicao_cursor_x(0), posicao_cursor_y(0){

    if (numero_linhas < 1 || numero_linhas > Settings::ecra_max_linhas)
        throw std::invalid_argument("Contrutor da classe Ecrã --> Número de linhas fora do interválo de valores válidos.");
    if (numero_colunas < 1 || numero_colunas > Settings::ecra_max_colunas)
        throw std::invalid_argument("Contrutor da classe Ecrã --> Número de colunas fora do interválo de valores válidos.");

    limpaBuffer();
}


Ecra::Ecra() : Ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas){}


bool Ecra::definePosicaoCursor(int linha, int coluna) {
    if (!validaCoordenadas(coluna, linha))
        return false;

    posicao_cursor_x = coluna;
    posicao_cursor_y = linha;
    //trataCoordenadas(posicao_cursor_x, posicao_cursor_y);
    return true;
}

//nao utilizada
void Ecra::trataCoordenadas(int &x, int &y) {
    if (x < 0) x = 0;
    if (x >= Settings::ecra_max_colunas) x = Settings::ecra_max_colunas - 1;
    if (y < 0) y = 0;
    if (y >= Settings::ecra_max_linhas) y = Settings::ecra_max_linhas - 1;
}

bool Ecra::validaCoordenadas(int x, int y)  const{
    if (x < 0 || x >= Settings::ecra_max_colunas || y < 0 || y >= Settings::ecra_max_linhas)
        return false;

    return true;
}

void Ecra::desenhaRectangulo(int largura, int altura) {

    int x1 = posicao_cursor_x;
    int x2 = posicao_cursor_x + largura - 1;
    int y1 = posicao_cursor_y;
    int y2 = posicao_cursor_y + altura - 1;

    //trataCoordenadas(x2,y2);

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

    for (int x=x1+1; x<x2; ++x) {
        if (validaCoordenadas(x,y1))    buffer[x][y1] = '-';
        if (validaCoordenadas(x,y2))    buffer[x][y2] = '-';
    }

    for (int y=y1+1; y<y2; ++y) {
        if (validaCoordenadas(x1,y))    buffer[x1][y] = '|';
        if (validaCoordenadas(x2,y))    buffer[x2][y] = '|';
    }

    if (validaCoordenadas(x1,y1))   buffer[x1][y1] = '+';
    if (validaCoordenadas(x2,y1))   buffer[x2][y1] = '+';
    if (validaCoordenadas(x1,y2))   buffer[x1][y2] = '+';
    if (validaCoordenadas(x2,y2))   buffer[x2][y2] = '+';

}

void Ecra::desenhaRegua(int numero_unidades, bool regua_horizontal) {

    if (numero_unidades < 0) numero_unidades *= -1;

    if (regua_horizontal)
        for (int i=0; i<numero_unidades; ++i){
            buffer[posicao_cursor_x+i][posicao_cursor_y] = (char)('A' + i);
            if (posicao_cursor_x + i == tam_horiz - 1) break;
        }
    else
        for (int i=0; i<numero_unidades; ++i){
            buffer[posicao_cursor_x][posicao_cursor_y+i] = (char)('A' + i);
            if (posicao_cursor_y + i == tam_vert - 1) break;
        }
}

void Ecra::escreveTexto(string texto, bool texto_horizontal) {

    int i = 0;
    if (texto_horizontal){
        for (char letra : texto) {
            buffer[posicao_cursor_x+i][posicao_cursor_y] = letra;
            if (++i + posicao_cursor_x == tam_horiz) break;
        }
    }else{
        for (char letra : texto) {
            buffer[posicao_cursor_x][posicao_cursor_y+i] = letra;
            if (++i + posicao_cursor_y == tam_vert) break;
        }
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