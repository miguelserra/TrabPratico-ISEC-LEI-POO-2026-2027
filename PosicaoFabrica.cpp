//
// Created by miguel on 18/10/2026.
//

#include <cstdlib>
#include <ctime>
#include <stdexcept>

#include "PosicaoFabrica.h"

#include <ostream>
#include <sstream>

#include "Settings.h"
#include "auxiliares/Random.h"


//CONSTRUTORES
PosicaoFabrica::PosicaoFabrica(char char_tipo_terreno)
    : tipo(char_tipo_terreno), qtd_materia_prima(0), pmaquina_instalada(nullptr) {

    if (!redefineTipoTerreno(tipo))
        throw std::invalid_argument("Construtor da classe Terreno --> Tipo de terreno não é válido.");

}

PosicaoFabrica::PosicaoFabrica() : PosicaoFabrica(' ') {}

PosicaoFabrica::~PosicaoFabrica() {
    delete pmaquina_instalada;
}

//METODOS
char PosicaoFabrica::obtemTipoTerreno() const       { return tipo; }
char PosicaoFabrica::obtemSimboloTerreno() const    { return simbolo; }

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
    simbolo = char_tipo_terreno;

    return true;
}

int PosicaoFabrica::obtemQtdMateriaPrima() const{
    return qtd_materia_prima;
}

bool PosicaoFabrica::instalaMaquina(Maquina* pmaquina) {

    if (pmaquina_instalada != nullptr) { return false; }

    pmaquina_instalada = pmaquina;
    simbolo = pmaquina->obtemSimboloMaquina();
    return true;
}

Maquina * PosicaoFabrica::obtemMaquinaInstalada() const {
    return pmaquina_instalada;
}

bool PosicaoFabrica::removeMaquinaInstalada() {
    if (pmaquina_instalada == nullptr) { return false; }
    delete pmaquina_instalada;
    pmaquina_instalada = nullptr;
    simbolo = tipo;
    return true;
}

string PosicaoFabrica::obtemInfoCompleta() const {

    ostringstream output;

    //tipo de terreno
    switch(tipo) {
        case ' ':
            output << "[ ] Solo" << endl;
            break;
        case '#':
            output << "[#] Cratera" << endl;
            break;
        case '%':
            output << "[%] Deposito Fe" << endl;
            break;
        case '$':
            output << "[$] Deposito Si" << endl;
            break;
        case '~':
            output << "[~] Deposito H2O" << endl;
            break;
        default:
            break;
    }

    //quandidade mat prima
    switch(tipo) {
        case ' ':
        case '#':
            output << "N/A" << endl;
            break;
        case '%':
        case '$':
        case '~':
            output << qtd_materia_prima << endl;
            break;
        default:
            break;
    }

    output << pmaquina_instalada->obtemDescricaoMaquina() << endl;

    output << pmaquina_instalada->listaItems() << endl;

    output << pmaquina_instalada->obtemPeriodoOperacao() << endl;

    return output.str();
}
