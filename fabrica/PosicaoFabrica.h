//
// Created by miguel on 29/11/2026.
//

#ifndef POSICAOFABRICA_H
#define POSICAOFABRICA_H


//Forward Declaration
class Terreno; //Usei o chatGPT aqui - tava a ter circularidade de declarações
class Maquina;

class PosicaoFabrica{
public:
    PosicaoFabrica();
    PosicaoFabrica( const PosicaoFabrica& outro );
    PosicaoFabrica& operator=( const PosicaoFabrica& outro );

    ~PosicaoFabrica();
    Terreno* obtemPtrTerreno() const;
    Maquina* obtemPtrMaquina() const;
    bool atribuiTerreno( Terreno* pterr );
    bool atribuiMaquina( Maquina* pmaq );

    void removeMaquina();

private:
    Terreno* pterreno;
    Maquina* pmaquina;
};

#endif //POSICAOFABRICA_H
