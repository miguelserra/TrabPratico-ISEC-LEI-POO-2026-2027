#include "RepresentaFabrica.h"
#include "Simulador.h"

int main() {


    Simulador simulador;
    //Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
    RepresentaFabrica ui(simulador);
    ui.correSimulacao();

    return 0;

}