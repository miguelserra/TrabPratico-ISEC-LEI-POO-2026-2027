//
// Created by miguel on 28/11/2026.
//

#include "Terreno.h"

#include "Cratera.h"
#include "DepositoFerro.h"
#include "DepositoGelo.h"
#include "DepositoSilicio.h"
#include "Solo.h"
#include "../auxiliares/Random.h"


Terreno::Terreno(char simbolo, string tipo, bool aceita_maquinas, int qtd_mat_prima)
    : simbolo_terreno(simbolo), designacao(tipo), aceita_maquinas(aceita_maquinas), qtd_materia_prima(qtd_mat_prima) {}


Terreno* Terreno::criaTerrenoPorSimbolo(char simbolo) {
    switch (simbolo) {
        case ' ':
        case '.':
            return new Solo;
        case '#':
            return new Cratera;
        case '%':
            return new DepositoFerro;
        case '$':
            return new DepositoSilicio;
        case '~':
            return new DepositoGelo;
        default:
            return nullptr;
    }
}


//METODOS
char Terreno::obtemSimbolo() const                  { return simbolo_terreno; }
string Terreno::obtemDesignacao() const             { return designacao; }
bool Terreno::aceitaMaquinas() const                { return aceita_maquinas; }
int Terreno::obtemQuantidadeMateriaPrima() const    { return qtd_materia_prima; }

Terreno* Terreno::transformar() {
    return nullptr;
}

void Terreno::decrementaQtdMateriaPrima() {
    qtd_materia_prima--;
}

string Terreno::obtemInfo() const {
    ostringstream output;
    output << "[" << simbolo_terreno << "] " << designacao << endl;
    output << (qtd_materia_prima == 0 ? "N/A" : to_string(qtd_materia_prima)) << endl;
    return output.str();
}

