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
    switch (simbolo) {
        case 'f':
            return "Minerio de ferro";
        case 's':
            return "Silicio bruto";
        case 'g':
            return "Gelo";
        case 'p':
            return "Placa de Ferro";
        case 'i':
            return "Silicio puro";
        case 'a':
            return "Agua";
        case 'k':
            return "Kit de Habitat";
        default:
            return "<DESCONHECIDO>";
    }
}

string Tradutor::traduzSimboloMaquina(const char simbolo) {
    switch (simbolo) {
        case 'P':
            return "Perfuradora";
        case 'R':
            return "Refinaria";
        case 'O':
            return "Oficina";
        case 'S':
            return "Silo";
        case 'L':
            return "Lancador";
        case '>':
        case '<':
        case '^':
        case 'v':
            return "Transportador";
        default:
            return "<DESCONHECIDA>";
    }
}

string Tradutor::traduzCharDirecao(char dir) {
    switch (dir) {
        case 'c':
            return "CIMA";
        case 'b':
            return "BAIXO";
        case 'e':
            return "ESQUERDA";
        case 'd':
            return "DIREITA";
        default:
            return "<DESCONHECIDO>";
    }
}


