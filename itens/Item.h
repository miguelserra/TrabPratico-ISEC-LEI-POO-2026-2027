//
// Created by miguel on 21/11/2026.
//

#ifndef PROJCLION_ITEM_H
#define PROJCLION_ITEM_H
#include <complex.h>

using namespace std;

class Item {

public:
    char obtemSimbolo() const;
    string obtemDesignacao() const;
protected:
    Item(char simbolo);

private:
    char simbolo;
    string designacao;
};


#endif //PROJCLION_ITEM_H
