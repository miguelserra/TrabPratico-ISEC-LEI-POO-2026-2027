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
    bool desenhaRectangulo(int x1, int y1, int x2, int y2);
    bool desenhaRegua(int x, int y, int num_caracteres, bool dirHorizontal);
    bool escreveTexto(int x, int y, string texto, bool dirHorizontal = true);
    string lerBuffer();
    bool limparBuffer();

private:
    const static int TAMHORIZ = 80;
    const static int TAMVERT = 40;
    char buffer[TAMHORIZ][TAMVERT];
};

#include <sstream>


#endif //PROJCLION_ECRA_H
