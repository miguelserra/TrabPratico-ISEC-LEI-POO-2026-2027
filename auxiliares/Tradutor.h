//
// Created by miguel on 22/11/2026.
//

#ifndef TRADUTOR_H
#define TRADUTOR_H
#include <string>

using namespace std;

class Tradutor {
public:
    Tradutor() = delete;
    static string traduzCood2ABC(int linha, int coluna);
    static string traduzSimboloItem(char simbolo);
    static string traduzSimboloMaquina(char simbolo);
    static char traduzDirecaoTransportador(char dir);
};


#endif //TRADUTOR_H
