//
// Created by miguel on 28/11/2026.
//

#include "Terreno.h"
#include "../auxiliares/Random.h"


Terreno::Terreno(char simbolo, string tipo, bool aceita_maquinas, int qtd_mat_prima)
    : simbolo_terreno(simbolo), tipo_terreno(tipo), aceita_maquinas(aceita_maquinas), qtd_materia_prima(qtd_mat_prima)
    , pmaquina_instalada(nullptr){}


Terreno::~Terreno() {
    delete pmaquina_instalada;
}


//METODOS
void Terreno::decrementaQtdMateriaPrima()       { qtd_materia_prima--; }
char Terreno::obtemSimboloTerreno() const       { return simbolo_terreno; }
Maquina* Terreno::obtemMaquinaInstalada() const { return pmaquina_instalada; }


bool Terreno::instalaMaquina(Maquina *pmaquina) {
    if ( !aceita_maquinas || pmaquina_instalada != nullptr ) { return false; }
    if ( !pmaquina_instalada->defineMorada(*this) ) { return false; };
    pmaquina_instalada = pmaquina;
    return true;
}


int Terreno::liquidaMaquinaInstalada() {
    if (pmaquina_instalada == nullptr) { return -1; }

    int custo_compra = pmaquina_instalada->obtemCustoCompra();
    delete pmaquina_instalada;
    pmaquina_instalada = nullptr;
    return custo_compra;
}


string Terreno::obtemInfoCompleta() const {
    ostringstream output;
    output << "[" << simbolo_terreno << "] " << tipo_terreno << endl;
    output << (qtd_materia_prima == 0 ? "N/A" : to_string(qtd_materia_prima)) << endl;
    if (pmaquina_instalada == nullptr) {
        output << "S/ Maquina" << endl;
        output << "N/A" << endl;
        output << "N/A" << endl;
    }else {
        output << pmaquina_instalada->obtemDescricaoMaquina() << endl;
        output << pmaquina_instalada->listaItems() << endl;
        output << pmaquina_instalada->obtemPeriodoOperacao() << endl;
    }
    return output.str();
}
