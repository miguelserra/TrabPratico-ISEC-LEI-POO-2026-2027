//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_PAINELESTADO_H
#define PROJCLION_PAINELESTADO_H


#include <string>
#include "Fabrica.h"
#include "Ecra.h"

using namespace std;

class RepresentaFabrica {

public:
    RepresentaFabrica(const Fabrica& fabrica, bool layout_horizontal = true);
    void adicionaFabrica(const Fabrica& fabrica);
    string printInformacaoFabrica();


private:
    const static int GRELHA_ESPACAMENTO = 2;
    const static int PADDING = 1;
    const static int FABRICA_RECTANG_L0 = 1; //linha canto sup+esq do rectangulo da fabrica
    const static int FABRICA_RECTANG_C0 = 1; //coluna canto sup+esq do rectangulo da fabrica
    const static int PAINEL_NUM_LINHAS = 12; //altura e largura do rectangulo do painel
    const static int PAINEL_NUM_COLUNAS = 40; //inclui bordo e padding - rever tamanho se necessario
    Ecra ecra;
    Fabrica fabrica_ref;
    int fabrica_area_l0;
    int fabrica_area_c0;
    int fabrica_area_l1;
    int fabrica_area_c1;
    int painel_area_l0;
    int painel_area_c0;
    int painel_area_l1;
    int painel_area_c1;
};



#endif //PROJCLION_PAINELESTADO_H
