//
// Created by miguel on 22/11/2026.
//

#include "Tradutor.h"

#include <sstream>

string Tradutor::traduzCood2ABC(int linha, int coluna) {
    ostringstream output;
    output << (char)('a'+linha);
    output << (char)('a'+coluna);
    return output.str();
}

string Tradutor::traduzSimboloItem(const char simbolo) {
    if (simbolo == 'f') { return "Minerio de ferro"; }
    if (simbolo == 's') { return "Silicio bruto"; }
    if (simbolo == 'g') { return "Gelo"; }
    if (simbolo == 'p') { return "Placa de Ferro"; }
    if (simbolo == 'i') { return "Silicio puro"; }
    if (simbolo == 'a') { return "Agua"; }
    if (simbolo == 'k') { return "Kit de Habitat"; }
    return "<DESCONHECIDO>";
}

string Tradutor::traduzSimboloMaquina(const char simbolo) {
    if (simbolo == 'P') { return "Perfuradora"; }
    if (simbolo == 'R') { return "Refinaria"; }
    if (simbolo == 'O') { return "Oficina"; }
    if (simbolo == 'S') { return "Silo"; }
    if (simbolo == 'L') { return "Lancador"; }
    if (simbolo == '>' || simbolo == '<' || simbolo =='^' || simbolo == 'v') { return "Transportador"; }
    return "<DESCONHECIDA>";
}

char Tradutor::traduzDirecaoTransportador(const char dir) {
    if (dir == 'c') { return '^'; }
    if (dir == 'b') { return 'v'; }
    if (dir == 'e') { return '<'; }
    if (dir == 'd') { return '>'; }
    return '?';
}
