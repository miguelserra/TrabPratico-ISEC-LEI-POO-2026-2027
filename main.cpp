#include <iostream>
#include <sstream>

#include "Settings.h"
#include "Ecra.h"
#include "Fabrica.h"


using namespace std;

int main() {

    //#################################################################################################################
    //VARS temporarias de teste
    int TAM_fabrica_linhas = 6;
    int TAM_fabrica_cols = 10;

    int retangulo_fab_l0 = 0;
    int retangulo_fab_c0 = 0;
    int TAM_retangulo_fab_linhas = TAM_fabrica_linhas + 3;
    int TAM_retangulo_fab_cols = TAM_fabrica_cols + 5;

    int retangulo_painel_l0 = retangulo_fab_l0;
    int retangulo_painel_c0 = retangulo_fab_c0 + TAM_retangulo_fab_cols + 2; //verificar se nao fica maior que 80
    int TAM_painel_estado_linhas = 12;
    int TAM_painel_estado_cols = 40;

    //#################################################################################################################

    try {
        Ecra ecra(TAM_retangulo_fab_linhas+3, 80);

        if (ecra.definePosicaoCursor(retangulo_fab_l0, retangulo_fab_c0))
            ecra.desenhaRectangulo(TAM_retangulo_fab_cols,TAM_retangulo_fab_linhas);

        if (ecra.definePosicaoCursor( retangulo_fab_l0+1,retangulo_fab_c0+3))
            ecra.desenhaRegua(TAM_fabrica_cols, true);
        if (ecra.definePosicaoCursor( retangulo_fab_l0+2, retangulo_fab_c0+2))
            ecra.desenhaRegua(TAM_fabrica_linhas, false);

        if (ecra.definePosicaoCursor(retangulo_painel_l0,retangulo_painel_c0))
            ecra.desenhaRectangulo(TAM_painel_estado_cols,TAM_painel_estado_linhas);

        if (ecra.definePosicaoCursor(retangulo_painel_l0+1, retangulo_painel_c0+2))
            ecra.escreveTexto("Instante:");
        if (ecra.definePosicaoCursor(retangulo_painel_l0+2, retangulo_painel_c0+2))
            ecra.escreveTexto("Creditos:");
        if (ecra.definePosicaoCursor(retangulo_painel_l0+3, retangulo_painel_c0+2))
            ecra.escreveTexto("Maquinas:");
        if (ecra.definePosicaoCursor(retangulo_painel_l0+4, retangulo_painel_c0+2))
            ecra.escreveTexto("Engenheiros:");
        if (ecra.definePosicaoCursor(retangulo_painel_l0+6, retangulo_painel_c0+2))
            ecra.escreveTexto("No ultimo instante:");



        string mapa = "6 10\n..%%......\n..%%...##.\n.......##.\n~~........\n~~....$$..\n......$$..";

        //Fabrica fabrica(TAM_fabrica_linhas, TAM_fabrica_cols);
        Fabrica fabrica(mapa);
        int l0 = retangulo_fab_l0 + 2;
        int c0 = retangulo_fab_c0 + 3;

        istringstream iss_mapa_fabrica(fabrica.obtemAreaFabrica());
        string linha_mapa_fabrica;
        for (int nl=0; nl<fabrica.obtemTAMlinhas(); ++nl) {
            getline(iss_mapa_fabrica, linha_mapa_fabrica);
            //if (ecra.definePosicaoCursor(l0 + nl, c0))
            ecra.definePosicaoCursor(l0 + nl, c0);
            ecra.escreveTexto(linha_mapa_fabrica);
        }



        cout << ecra.bufferParaString();


    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] em " << ex.what();
        return -1;
    }
    //Fabrica fabrica(26,26);




    return 0;

}