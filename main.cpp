#include "InterfaceUtilizador2.h"
#include "Simulador.h"

int main() {


    Simulador simulador;
    InterfaceUtilizador ui(simulador);
    ui.inicia();

    return 0;

}