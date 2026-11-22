//
// Created by miguel on 21/11/2026.
//

#ifndef PROJCLION_ITEM_H
#define PROJCLION_ITEM_H
#include <complex.h>


class Item {

public:

    char obtemSimbolo() const;

protected:
    Item(char simbolo);

private:
    char simbolo;
};


#endif //PROJCLION_ITEM_H
