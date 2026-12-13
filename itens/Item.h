//
// Created by miguel on 21/11/2026.
//

#ifndef ITEM_H
#define ITEM_H
#include <complex.h>

using namespace std;

class Item{
public:
    Item( const Item& outro ) = default;
    Item& operator=( const Item& outro ) = default;
    virtual ~Item() = default;
    virtual Item* clone() const = 0;

    virtual Item* transforma() = 0;

    char obtemSimbolo() const;
    string obtemDesignacao() const;
    int obtemValor() const;
    int obtemInstanteUltimaMovimentacao() const;
    void guardInstanteUltimaMovimentacao( int instante );

protected:
    Item( char simbolo, int valor );

private:
    char simbolo;
    string designacao;
    int valor;
    int instante_ultima_movimentacao;
};


#endif //ITEM_H
