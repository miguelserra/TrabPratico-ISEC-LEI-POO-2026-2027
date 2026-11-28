//
// Created by miguel on 28/11/2026.
//

#include "Terreno.h"
#include "../auxiliares/Random.h"


Terreno::Terreno(char simbolo, string tipo, int qtd_MIN_materia_prima, int qtd_MAX_materia_prima)
    : simbolo_terreno(simbolo), tipo_terreno(tipo) {

    qtd_materia_prima = Random::getRandom(qtd_MIN_materia_prima, qtd_MAX_materia_prima);
}


Terreno::~Terreno() {
    delete pmaquina_instalada;
}



//METODOS
string Terreno::obtemTipoTerreno() const            { return tipo_terreno; }
char Terreno::obtemSimboloTerreno() const           { return simbolo_terreno; }
int Terreno::obtemQtdMateriaPrima() const           { return qtd_materia_prima; }
Maquina * Terreno::obtemMaquinaInstalada() const    { return pmaquina_instalada; }

string Terreno::obtemInfoCompleta() const {

    ostringstream output;

    //tipo de terreno
    switch(simbolo_terreno) {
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
    switch(simbolo_terreno) {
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
