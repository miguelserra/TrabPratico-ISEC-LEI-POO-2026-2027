//
// Created by miguel on 18/10/2026.
//

#include "Terreno.h"
#include "Settings.h"

#include <cstdlib>
#include <ctime>
#include <stdexcept>

//CONSTRUTORES
Terreno::Terreno(char char_tipo_terreno) : tipo(char_tipo_terreno), qtd_materia_prima(0){

    if (!redefineTipoTerreno(tipo))
        throw std::invalid_argument("Construtor da classe Terreno --> Tipo de terreno não é válido.");

}

Terreno::Terreno() : Terreno(' ') {}

//METODOS
char Terreno::obtemTipoTerreno() const {
    return tipo;
}

bool Terreno::redefineTipoTerreno(char char_tipo_terreno) {

    if (char_tipo_terreno == '.') char_tipo_terreno = ' ';

    if (char_tipo_terreno != ' ' && char_tipo_terreno != '#' && char_tipo_terreno != '%'
        && char_tipo_terreno != '$' && char_tipo_terreno != '~') {
        return false;
    }

    if (char_tipo_terreno == '%' || char_tipo_terreno == '$' || char_tipo_terreno == '~') {         // é um deposito

        int max = Settings::deposito_quantidade_max;
        int min = Settings::deposito_quantidade_min;

        std::srand(std::time({}));
        qtd_materia_prima = std::rand() % (max - min + 1) + min;
    }

    tipo = char_tipo_terreno;

    return true;
}
