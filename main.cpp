#include <iostream>

#include "Ecra.h"

using namespace std;

int main(int argc, char* argv[]) {

    //#################################################################################################################
    //VARS temporarias de teste antes de definir args e settings
    int TAMfabricaX = 26, TAMfabricaY = 10;
    int TAMretanguloFabX = TAMfabricaX + 3;
    int TAMretanguloFabY = TAMfabricaY + 3;
    int X1retanguloFab = 0;
    int Y1retanguloFab = 0;

    int TAMdashboardX = 40, TAMdashboardY = 12;
    int X1retanguloDash = X1retanguloFab + TAMretanguloFabX + 2; //verificar se nao fica maior que 80
    int Y1retanguloDash = Y1retanguloFab;
    //#################################################################################################################

    Ecra ecra;

    ecra.desenhaRectangulo(X1retanguloFab,Y1retanguloFab,TAMretanguloFabX,TAMretanguloFabY);
    ecra.desenhaRegua(X1retanguloFab+2, Y1retanguloFab+1, TAMfabricaX, true);
    ecra.desenhaRegua(X1retanguloFab+1, Y1retanguloFab+2, TAMfabricaY, false);

    ecra.desenhaRectangulo(X1retanguloDash,Y1retanguloDash,TAMdashboardX,TAMdashboardY);

    cout << ecra.lerBuffer();

    return 0;

}