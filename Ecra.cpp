//
// Created by miguel on 18/10/2026.
//

#include "Ecra.h"
#include <sstream>
#include <stdexcept>


Ecra::Ecra(int numero_linhas, int numero_colunas)
        : tam_vert(numero_linhas), tam_horiz(numero_colunas), posicao_cursor_coluna(0), posicao_cursor_linha(0){

    validaDimensoes(numero_linhas, numero_colunas);
    limpaBuffer();
}


Ecra::Ecra() : Ecra(Settings::ecra_max_linhas, Settings::ecra_max_colunas){}

void Ecra::resize(int numero_linhas, int numero_colunas) {

    validaDimensoes(numero_linhas, numero_colunas);
    tam_vert = numero_linhas;
    tam_horiz = numero_colunas;
    limpaBuffer();
}

void Ecra::validaDimensoes(int numero_linhas, int numero_colunas) {

    if (numero_linhas < 1 || numero_linhas > Settings::ecra_max_linhas)
        throw std::invalid_argument("Ecra.resize --> Número de linhas fora do intervalo de valores válidos.");
    if (numero_colunas < 1 || numero_colunas > Settings::ecra_max_colunas)
        throw std::invalid_argument("Ecra.resize --> Número de colunas fora do intervalo de valores válidos.");

}


bool Ecra::definePosicaoCursor(int linha, int coluna) {

    if (!validaCoordenadas(linha, coluna))
        return false;

    posicao_cursor_coluna = coluna;
    posicao_cursor_linha = linha;

    return true;

}

bool Ecra::validaCoordenadas(int linha, int coluna)  const{

    if (linha < 0 || linha >= tam_vert || coluna < 0 || coluna >= tam_horiz)
        return false;

    return true;

}

void Ecra::desenhaRectangulo(int altura, int largura) {

    int l1 = posicao_cursor_linha;
    int c1 = posicao_cursor_coluna;
    int l2 = posicao_cursor_linha + altura - 1;
    int c2 = posicao_cursor_coluna + largura - 1;

    int aux;
    if (l1 > l2) {
        aux = l2;
        l2 = l1;
        l1 = aux;
    }

    if (c1 > c2) {
        aux = c2;
        c2 = c1;
        c1 = aux;
    }

    for (int l=l1+1; l<l2; ++l) {
        if (validaCoordenadas(l,c1))    buffer[l][c1] = '|';
        if (validaCoordenadas(l,c2))    buffer[l][c2] = '|';
    }

    for (int c=c1+1; c<c2; ++c) {
        if (validaCoordenadas(l1,c))    buffer[l1][c] = '-';
        if (validaCoordenadas(l2,c))    buffer[l2][c] = '-';
    }

    if (validaCoordenadas(l1,c1))   buffer[l1][c1] = '+';
    if (validaCoordenadas(l1,c2))   buffer[l1][c2] = '+';
    if (validaCoordenadas(l2,c1))   buffer[l2][c1] = '+';
    if (validaCoordenadas(l2,c2))   buffer[l2][c2] = '+';

}

void Ecra::desenhaRegua(int numero_unidades, bool regua_horizontal) {

    if (numero_unidades < 0) numero_unidades *= -1;

    if (regua_horizontal)
        for (int i=0; i<numero_unidades; ++i){
            if ( !validaCoordenadas(posicao_cursor_linha, posicao_cursor_coluna+i))    break;
            buffer[posicao_cursor_linha][posicao_cursor_coluna+i] = (char)('A' + i);
        }
    else
        for (int i=0; i<numero_unidades; ++i){
            if ( !validaCoordenadas(posicao_cursor_linha+i, posicao_cursor_coluna) )    break;
            buffer[posicao_cursor_linha+i][posicao_cursor_coluna] = (char)('A' + i);
        }
}


void Ecra::escreveTexto(string texto, bool texto_horizontal) {

    if (texto_horizontal){
        for (int i=0; i<(int)texto.length(); ++i){
            if ( !validaCoordenadas(posicao_cursor_linha, posicao_cursor_coluna+i) )    break;
            buffer[posicao_cursor_linha][posicao_cursor_coluna+i] = texto[i];
        }
    }else{
        for (int i=0; i<(int)texto.length(); ++i){
            if ( !validaCoordenadas(posicao_cursor_linha+i, posicao_cursor_coluna) )    break;
            buffer[posicao_cursor_linha+i][posicao_cursor_coluna] = texto[i];
        }
    }
}


string Ecra::bufferParaString() const{

    ostringstream output;

    for (int nl=0; nl<tam_vert; ++nl) {
        for (int nc=0; nc<tam_horiz; ++nc)
            output << buffer[nl][nc];
        output << endl;
    }

    return output.str();
}

void Ecra::limpaBuffer(int l0 , int c0, int l1, int c1) {
    for (int c=c0; c<=c1; ++c)
        for (int l=l0; l<=l1; ++l)
            buffer[l][c] = ' ';
}