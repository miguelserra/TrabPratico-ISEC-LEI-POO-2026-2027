#include "InterfaceGrafica.h"
#include "Simulador.h"

int main() {


    Simulador simulador;
    //Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
    InterfaceGrafica ui(simulador);
    ui.correSimulacao();

    return 0;

}