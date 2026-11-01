//
// Created by miguel on 18/10/2026.
//

#include "SimuladorFabricaEmMarte.h"

#include <iostream>
#include <stdexcept>


SimuladorFabricaEmMarte::SimuladorFabricaEmMarte() : fabrica_ptr(nullptr), representa_fabrica_ptr(nullptr){}

SimuladorFabricaEmMarte::~SimuladorFabricaEmMarte() {
    //delete(representa_fabrica_ptr);
    //delete(fabrica_ptr);
}

bool SimuladorFabricaEmMarte::criaFabrica(int numero_linhas, int numero_colunas) {
    if (fabrica_ptr != nullptr)
        return false;

    Fabrica fabrica(numero_linhas, numero_colunas);
    subrotinaAuxCriacaoFabrica(fabrica);
    return true;
}

bool SimuladorFabricaEmMarte::carregaFabrica(string nome_ficheiro_txt_DUMMY) {
    if (fabrica_ptr != nullptr)
        return false;//throw logic_error("SimuladorFabricaEmMarte.carregaFabrica --> Uma fabrica já existe ou foi carregada");

    Fabrica fabrica(nome_ficheiro_txt_DUMMY);
    subrotinaAuxCriacaoFabrica(fabrica);
    return true;
}

void SimuladorFabricaEmMarte::subrotinaAuxCriacaoFabrica(Fabrica &fabrica) {
    fabrica_ptr = &fabrica;
    RepresentaFabrica representa_fabrica(fabrica);
    representa_fabrica_ptr = &representa_fabrica;
    cout << representa_fabrica.printInformacaoFabrica();
}

/*
string SimuladorFabricaEmMarte::lposicao(string posicao, int n) const {
    return "";
}
*/