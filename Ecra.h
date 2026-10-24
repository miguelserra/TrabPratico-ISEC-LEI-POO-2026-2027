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
    Ecra(int numero_linhas, int numero_colunas);
    Ecra();
    bool definePosicaoCursor(int linha, int coluna);
    void desenhaRectangulo(int largura, int altura);
    void desenhaRegua(int numero_unidades, bool regua_horizontal);
    void escreveTexto(string texto, bool texto_horizontal = true);
    string bufferParaString() const;
    void limpaBuffer();


private:
    void trataCoordenadas(int &x, int &y);
    bool validaCoordenadas(int x, int y) const;

private:
    int tam_vert;
    int tam_horiz;
    int posicao_cursor_x;
    int posicao_cursor_y; // remover o coordenada do canto sup e insercao e chamar teste metodo antes
    char buffer[Settings::ecra_max_colunas][Settings::ecra_max_colunas];

};


#endif //PROJCLION_ECRA_H
