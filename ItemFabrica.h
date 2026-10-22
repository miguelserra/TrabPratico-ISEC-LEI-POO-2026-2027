//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_ITEMFABRICA_H
#define PROJCLION_ITEMFABRICA_H


class ItemFabrica {
public:
    ItemFabrica(char tipo_item);
    void defineTipo(char tipo_item);
    char obtemTipo() const;
    int obtemValor() const;


private:
    char tipo_item;
    int valor;
};


#endif //PROJCLION_ITEMFABRICA_H
