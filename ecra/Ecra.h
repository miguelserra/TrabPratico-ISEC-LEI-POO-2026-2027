//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_ECRA_H
#define PROJCLION_ECRA_H

#include <string>
#include "../Settings.h"

using namespace std;

class Ecra {
public:
    Ecra(int numero_linhas, int numero_colunas);
    Ecra();
    void resize(int numero_linhas, int numero_colunas);
    void validaDimensoes(int numero_linhas, int numero_colunas);
    bool definePosicaoCursor(int linha, int coluna);
    void desenhaRectangulo(int altura, int largura);
    void desenhaRegua(int numero_unidades, bool regua_horizontal);
    void escreveTexto(string texto, bool texto_horizontal = true);
    string bufferParaString() const;
    void limpaBuffer(int l0 = 0, int c0 = 0, int l1 = Settings::ecra_max_linhas-1, int c1=Settings::ecra_max_colunas-1);

private:
    bool validaCoordenadas(int linha, int coluna) const;

private:
    int tam_vert;
    int tam_horiz;
    int posicao_cursor_linha; // remover o coordenada do canto sup e insercao e chamar teste metodo antes
    int posicao_cursor_coluna;
    char buffer[Settings::ecra_max_linhas][Settings::ecra_max_colunas];
};


#endif //PROJCLION_ECRA_H
