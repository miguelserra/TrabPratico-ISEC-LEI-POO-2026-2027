#include <iostream>
#include <sstream>

#include "Settings.h"
#include "RepresentaFabrica.h"
#include "Fabrica.h"


using namespace std;


int main() {

    //#################################################################################################################
    //VARS temporarias de teste
    int fabrica_num_linhas = 10;
    int fabrica_num_colunas = 26;
    //#################################################################################################################


    try {
        //Fabrica fabrica("mapa_fabrica.txt");
        Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
        RepresentaFabrica representa_fabrica(fabrica);
        cout << representa_fabrica.printInformacaoFabrica();

    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] " << ex.what();
        return -1;
    }





    return 0;

}