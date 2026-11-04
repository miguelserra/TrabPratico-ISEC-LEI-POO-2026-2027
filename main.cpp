#include <iomanip>
#include <iostream>
#include <sstream>

#include "RepresentaFabrica.h"
#include "Fabrica.h"


using namespace std;


string lposicao(Fabrica& fabrica_ref, const string posicao, int n=0) {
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

    output << endl << "+---------+------------------+------------------+" << endl;
    output << "| Posicao | Tipo de Terreno  | Matéria Prima    |" << endl;
    output << "+---------+------------------+------------------+" << endl;

    bool tem_posicoes_validas = false;
    for (int i=-n; i<=n; ++i) {

        if (linha + i < 0 || linha + i > fabrica_ref.obtemNumLinhas() - 1)
            continue;

        for (int j=-n; j<=n; ++j) {

            if (coluna + j < 0 || coluna + j > fabrica_ref.obtemNumColunas() - 1)
                continue;


            if (i==0 && j == 0) {
                output << "|   " << (char)('a'+linha+i) << (char)('a'+coluna+j) << setw(4) << left << " *";
            }else {
                output << "|   " << (char)('a'+linha+i) << setw(5) << left << (char)('a'+coluna+j);
            }





            istringstream iss_info_posicao(fabrica_ref.obtemInfoPosicao(linha+i, coluna+j));
            string linha_info_posicao;

            for (int k=0; k<2; ++k) {
                getline(iss_info_posicao, linha_info_posicao);
                output << "| " << setw(17) << left << linha_info_posicao;
            }

            output << "|" << endl;
            tem_posicoes_validas = true;
        }
    }


    if (!tem_posicoes_validas){
        output << "|" << setw(63) << right << "|" << endl;
        output << "|" << setw(62) <<"*** PESQUISA NAO DEVOLVEU POSICOES VALIDAS ***         " << "|" << endl;
        output << "|" << setw(63) << right << "|" << endl;
    }

    output << "+---------+------------------+------------------+" << endl;



    return output.str();

}


int main() {

    //#################################################################################################################
    //VARS temporarias de teste
    int fabrica_num_linhas = 10;
    int fabrica_num_colunas = 26;
    //#################################################################################################################


    try {
        Fabrica fabrica("mapa_fabrica.txt");
        //Fabrica fabrica(fabrica_num_linhas, fabrica_num_colunas);
        RepresentaFabrica representa_fabrica(fabrica);
        cout << representa_fabrica.printInformacaoFabrica();

        cout << lposicao(fabrica, "dc", 2);

    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] " << ex.what();
        return -1;
    }


    return 0;

}