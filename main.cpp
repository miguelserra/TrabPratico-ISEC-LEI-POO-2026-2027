#include <iostream>
#include <sstream>

#include "Settings.h"
#include "RepresentaFabrica.h"
#include "Fabrica.h"


using namespace std;

string lposicao(string posicao, int n = 0) const {

    if (n < 0) throw invalid_argument("LPosicao --> argumento n tem se ser positivo ou zero (default)");



}


int main() {

    //#################################################################################################################
    //VARS temporarias de teste
    int fabrica_num_linhas = 10;
    int fabrica_num_colunas = 26;
    string mapa = "6 10\n..%%......\n..%%...##.\n.......##.\n~~........\n~~....$$..\n......$$..";
    //#################################################################################################################

    try {

        Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
        //Fabrica fabrica(mapa);
        RepresentaFabrica representa_fabrica(fabrica);

        cout << representa_fabrica.printInformacaoFabrica();

    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] em " << ex.what();
        return -1;
    }





    return 0;

}