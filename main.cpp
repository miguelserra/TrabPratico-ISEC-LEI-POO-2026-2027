#include <iostream>
#include <sstream>

#include "Settings.h"
#include "RepresentaFabrica.h"
#include "Fabrica.h"
#include "SimuladorFabricaEmMarte.h"


using namespace std;


int main() {

    //#################################################################################################################
    //VARS temporarias de teste
    int fabrica_num_linhas = 10;
    int fabrica_num_colunas = 26;
    string mapa = "6 10\n..%%......\n..%%...##.\n.......##.\n~~........\n~~....$$..\n......$$..";
    //#################################################################################################################

    SimuladorFabricaEmMarte simulador;

    try {

        simulador.criaFabrica(fabrica_num_linhas, fabrica_num_colunas);
        //simulador.carregaFabrica(mapa);

    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] em " << ex.what();
        return -1;
    }





    return 0;

}