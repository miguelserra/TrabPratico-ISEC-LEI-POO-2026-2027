//
// Created by miguel on 28/11/2026.
//

#include "Terreno.h"
#include "../auxiliares/Random.h"


Terreno::Terreno(char simbolo, string tipo, bool aceita_maquinas)
    : simbolo_terreno(simbolo), tipo_terreno(tipo), aceita_maquinas(aceita_maquinas), qtd_materia_prima(0){}


Terreno::~Terreno() {
    delete pmaquina_instalada;
}


//METODOS
string Terreno::obtemTipoTerreno() const            { return tipo_terreno; }
char Terreno::obtemSimboloTerreno() const           { return simbolo_terreno; }
int Terreno::decrementaQtdMateriaPrima(int qtd)     { return qtd_materia_prima; }
Maquina * Terreno::obtemMaquinaInstalada() const    { return pmaquina_instalada; }


bool Terreno::instalaMaquina(Maquina *pmaquina) {
    if (!aceita_maquinas || pmaquina != nullptr) { return false; }
    pmaquina_instalada = pmaquina;
    simbolo_terreno = pmaquina->obtemSimboloMaquina(); //para aparecer no ecra
    return true;
}

string Terreno::obtemInfoCompleta() const {
    ostringstream output;
    output << "[" << simbolo_terreno << "] " << tipo_terreno << endl;
    output << (qtd_materia_prima == 0 ? "N/A" : to_string(qtd_materia_prima)) << endl;
    output << pmaquina_instalada->obtemDescricaoMaquina() << endl;
    output << pmaquina_instalada->listaItems() << endl;
    output << pmaquina_instalada->obtemPeriodoOperacao() << endl;
    return output.str();
}
