//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_ECRA_H
#define PROJCLION_ECRA_H

#include <string>
#include <sstream>

using namespace std;

class Ecra {
public:
    Ecra();
    bool desenhaRectangulo(int x_insercao, int y_insercao, int largura, int altura);
    bool desenhaRegua(int x_insercao, int y_insercao, int num_caracteres, bool dirHorizontal);
    bool escreveTexto(int x_insercao, int y_insercao, string texto, bool dirHorizontal = true);
    string lerBuffer();
    bool limparBuffer();

private:
    const static int TAMHORIZ = 80;
    const static int TAMVERT = 40;
    char buffer[TAMHORIZ][TAMVERT];
};


#endif //PROJCLION_ECRA_H
