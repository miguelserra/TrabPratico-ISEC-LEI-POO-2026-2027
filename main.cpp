#include <iostream>

#include "Settings.h"
#include "Ecra.h"
#include "Fabrica.h"


using namespace std;

int main(int argc, char* argv[]) {

    //#################################################################################################################
    //VARS temporarias de teste antes de definir args e settings
    int TAMfabricaX = 26;
    int TAMfabricaY = 10;
    int TAMretanguloFabX = TAMfabricaX + 3;
    int TAMretanguloFabY = TAMfabricaY + 3;
    int X1retanguloFab = 0;
    int Y1retanguloFab = 0;

    int TAMpainelEstadoX = 40, TAMpainelEstadoY = 12;
    int X1retanguloDash = X1retanguloFab + TAMretanguloFabX + 2; //verificar se nao fica maior que 80
    int Y1retanguloDash = Y1retanguloFab;
    //#################################################################################################################

    Ecra ecra;
    Fabrica fabrica;

    ecra.desenhaRectangulo(X1retanguloFab,Y1retanguloFab,TAMretanguloFabX,TAMretanguloFabY);
    ecra.desenhaRegua(X1retanguloFab+2, Y1retanguloFab+1, TAMfabricaX, true);
    ecra.desenhaRegua(X1retanguloFab+1, Y1retanguloFab+2, TAMfabricaY, false);

    ecra.desenhaRectangulo(X1retanguloDash,Y1retanguloDash,TAMpainelEstadoX,TAMpainelEstadoY);

    ecra.escreveTexto(X1retanguloDash+2, Y1retanguloDash+1,"Instante:");
    ecra.escreveTexto(X1retanguloDash+2, Y1retanguloDash+2,"Creditos:");
    ecra.escreveTexto(X1retanguloDash+2, Y1retanguloDash+3,"Maquinas:");
    ecra.escreveTexto(X1retanguloDash+2, Y1retanguloDash+4,"Engenheiros:");
    ecra.escreveTexto(X1retanguloDash+2, Y1retanguloDash+6,"No último instante:");

    cout << ecra.bufferParaString();


    return 0;

}