#include "InterfaceUtilizador.h"
#include "Simulador.h"

int main() {


    Simulador simulador;
    //Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
    InterfaceUtilizador ui(simulador);
    ui.correSimulacao();

    return 0;

}