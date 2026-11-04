#include <iostream>
#include <sstream>

#include "RepresentaFabrica.h"
#include "Fabrica.h"


using namespace std;


string lposicao(Fabrica& fabrica, const string posicao, int n=0) {
    /*
    lposicao <lc> [n] (exemplo: lposicao df 2)
    Mostra a informação da posição indicada: tipo de terreno (e a quantidade de matéria-prima, se for um
    depósito). Se for indicado o valor n,
    mostra a informação de todas as posições dentro do quadrado de raio n centrado em lc.
    */

    if (posicao.length() != 2) throw invalid_argument("LPosicao --> Posicao inserida é invalida");
    if (n<0) throw invalid_argument("LPosicao --> Parametro n deve ter valor positivo ou zero");

    int linha = posicao.at(0) - 'a';
    int coluna = posicao.at(1) - 'a';

    ostringstream output;
    PosicaoFabrica terreno;
    /*
    for (int i=n; i<=n; ++i) {

        if (linha + i < 0 || linha + i > fabrica.obtemNumLinhas() - 1)
            continue;

        for (int j=-n; j<=n; ++j) {

            if (coluna + j < 0 || coluna + j > fabrica.obtemNumColunas() - 1)
                continue;

            terreno = fabrica.obtemTerrenosString()[linha + i][coluna + j];
            output << "" << endl;
        }
    }
*/
    return "";

}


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


        lposicao(fabrica, "dd", 1);

    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] " << ex.what();
        return -1;
    }




    return 0;

}