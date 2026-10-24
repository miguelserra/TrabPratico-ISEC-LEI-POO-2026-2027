#include <iostream>

#include "Settings.h"
#include "Ecra.h"



using namespace std;

int main(int argc, char* argv[]) {

    //#################################################################################################################
    //VARS temporarias de teste
    int TAMfabricaX = 20;
    int TAMfabricaY = 9;
    int TAMretanguloFabX = TAMfabricaX + 4;
    int TAMretanguloFabY = TAMfabricaY + 3;
    int X1retanguloFab = 0;
    int Y1retanguloFab = 0;

    int TAMpainelEstadoX = 40, TAMpainelEstadoY = 12;
    int X1retanguloDash = X1retanguloFab + TAMretanguloFabX + 2; //verificar se nao fica maior que 80
    int Y1retanguloDash = Y1retanguloFab;
    //#################################################################################################################

    try {
        Ecra ecra(TAMretanguloFabY, 80);

        ecra.definePosicaoCursor(Y1retanguloFab, X1retanguloFab);
        ecra.desenhaRectangulo(TAMretanguloFabX,TAMretanguloFabY);

        ecra.definePosicaoCursor( Y1retanguloFab+1,X1retanguloFab+2);
        ecra.desenhaRegua(TAMfabricaX, true);
        ecra.definePosicaoCursor( Y1retanguloFab+1, X1retanguloFab+2);
        ecra.desenhaRegua(TAMfabricaY, false);

        ecra.definePosicaoCursor(Y1retanguloDash,X1retanguloDash);
        ecra.desenhaRectangulo(TAMpainelEstadoX,TAMpainelEstadoY);

        ecra.definePosicaoCursor(Y1retanguloDash+1, X1retanguloDash+2);
        ecra.escreveTexto("Instante:");
        ecra.definePosicaoCursor(Y1retanguloDash+2, X1retanguloDash+2);
        ecra.escreveTexto("Creditos:");
        ecra.definePosicaoCursor(Y1retanguloDash+3, X1retanguloDash+2);
        ecra.escreveTexto("Maquinas:");
        ecra.definePosicaoCursor(Y1retanguloDash+4, X1retanguloDash+2);
        ecra.escreveTexto("Engenheiros:");
        ecra.definePosicaoCursor(Y1retanguloDash+6, X1retanguloDash+2);
        ecra.escreveTexto("No ultimo instante:");

        cout << ecra.bufferParaString();
    }catch (std::invalid_argument const& ex) {
        cout << "[ERRO: ARG. INVÁLIDOS] em " << ex.what();
        return -1;
    }
    //Fabrica fabrica(26,26);




    return 0;

}