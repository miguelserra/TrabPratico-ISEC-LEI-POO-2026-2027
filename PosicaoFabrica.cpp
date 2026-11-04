//
// Created by miguel on 18/10/2026.
//

#include <cstdlib>
#include <ctime>
#include <stdexcept>

#include "PosicaoFabrica.h"
#include "Settings.h"
#include "Random.h"


//CONSTRUTORES
PosicaoFabrica::PosicaoFabrica(char char_tipo_terreno) : tipo(char_tipo_terreno), qtd_materia_prima(0){

    if (!redefineTipoTerreno(tipo))
        throw std::invalid_argument("Construtor da classe Terreno --> Tipo de terreno não é válido.");

}

PosicaoFabrica::PosicaoFabrica() : PosicaoFabrica(' ') {}

//METODOS
char PosicaoFabrica::obtemTipoTerreno() const {
    return tipo;
}

bool PosicaoFabrica::redefineTipoTerreno(char char_tipo_terreno) {

    if (char_tipo_terreno == '.') char_tipo_terreno = ' ';

    if (char_tipo_terreno != ' ' && char_tipo_terreno != '#' && char_tipo_terreno != '%'
        && char_tipo_terreno != '$' && char_tipo_terreno != '~') {
        return false;
    }

    if (char_tipo_terreno == '%' || char_tipo_terreno == '$' || char_tipo_terreno == '~') {
        // é um deposito
        qtd_materia_prima = Random::getRandom(Settings::deposito_quantidade_min, Settings::deposito_quantidade_max);
    }

    tipo = char_tipo_terreno;

    return true;
}

int PosicaoFabrica::obtemQtdMateriaPrima() const{
    return qtd_materia_prima;
}
