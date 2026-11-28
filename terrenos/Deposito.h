//
// Created by miguel on 28/11/2026.
//

#ifndef DEPOSITO_H
#define DEPOSITO_H


class Deposito : public Terreno{

public:
    Deposito();
    bool instalaMaquina(Maquina* pmaquina) override;

private:
    static const char simbolo = '~';
    inline static const string tipo = "Solo";
    static const int max_qtd_materia_prima = Settings::deposito_quantidade_min;
    static const int min_qtd_materia_prima = Settings::deposito_quantidade_max;

};


#endif //DEPOSITO_H
