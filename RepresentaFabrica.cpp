//
// Created by miguel on 18/10/2026.
//

#include "RepresentaFabrica.h"

#include <sstream>
#include "Settings.h"
#include "Ecra.h"
#include "Fabrica.h"

RepresentaFabrica::RepresentaFabrica(const Fabrica &fabrica, bool layout_horizontal) : fabrica_ref(fabrica){

    int fabrica_area_num_linhas = fabrica_ref.obtemNumLinhas();
    int fabrica_area_num_colunas = fabrica_ref.obtemNumColunas();

    //largura do rectangulo fabrica incluindo bordos, padding e reguas
    int fabrica_rectang_num_linhas = fabrica_area_num_linhas + (PADDING + 1) * 2;
    int fabrica_rectang_num_colunas = fabrica_area_num_colunas + (PADDING + 2) * 2;
    int painel_rectang_num_linhas = PAINEL_NUM_LINHAS + PADDING*2 ;
    int painel_rectang_num_colunas = PAINEL_NUM_COLUNAS + PADDING*2;
    fabrica_area_l0 = FABRICA_RECTANG_L0 + PADDING + 1;
    fabrica_area_c0 = FABRICA_RECTANG_C0 + PADDING + 2;
    fabrica_area_l1 = fabrica_area_l0 + fabrica_area_num_linhas;
    fabrica_area_c1 = fabrica_area_c0 + fabrica_area_num_colunas;

    //calculo da posiçao do painel e define tamnho do painel com espaço livre
    int min_linhas = fabrica_rectang_num_linhas > painel_rectang_num_linhas ?
                            fabrica_rectang_num_linhas : painel_rectang_num_linhas;
    int min_cols = fabrica_rectang_num_colunas > painel_rectang_num_colunas ?
                            fabrica_rectang_num_colunas : painel_rectang_num_colunas;

    int ecra_num_linhas = min_linhas + PADDING;
    int ecra_num_colunas = min_cols + PADDING;
    int painel_rectangulo_l0 = FABRICA_RECTANG_L0;
    int painel_rectangulo_c0 = FABRICA_RECTANG_C0;

    if (layout_horizontal) {
        painel_rectangulo_c0 += fabrica_rectang_num_colunas + GRELHA_ESPACAMENTO;
        ecra_num_colunas += GRELHA_ESPACAMENTO + PAINEL_NUM_COLUNAS + PADDING*2 ;
    }else {
        painel_rectangulo_l0 += fabrica_rectang_num_linhas + GRELHA_ESPACAMENTO;
        ecra_num_linhas += GRELHA_ESPACAMENTO + PAINEL_NUM_LINHAS + PADDING*2;
    }

    //verifica limites
    if (ecra_num_linhas > Settings::ecra_max_linhas)    ecra_num_linhas = Settings::ecra_max_linhas;
    if (ecra_num_colunas > Settings::ecra_max_colunas)  ecra_num_colunas = Settings::ecra_max_colunas;

    //pontos extremos do painel para escrita
    painel_area_l0 = painel_rectangulo_l0 + PADDING;
    painel_area_c0 = painel_rectangulo_c0 + PADDING + 1;
    painel_area_l1 = painel_rectang_num_linhas - PADDING;
    painel_area_c1 = painel_rectang_num_colunas - PADDING;

    //prepara ecra
    ecra.resize(ecra_num_linhas, ecra_num_colunas);

    //rectangulo da fabrica
    if (ecra.definePosicaoCursor(FABRICA_RECTANG_L0, FABRICA_RECTANG_C0))
        ecra.desenhaRectangulo(fabrica_rectang_num_linhas,fabrica_rectang_num_colunas);

    //regua horizontal
    if (ecra.definePosicaoCursor( fabrica_area_l0-1,fabrica_area_c0))
        ecra.desenhaRegua(fabrica_ref.obtemNumColunas(), true);

    //regua vertical
    if (ecra.definePosicaoCursor( fabrica_area_l0, fabrica_area_c0-2))
        ecra.desenhaRegua(fabrica_ref.obtemNumLinhas(), false);

    //rcetangulo da painel
    if (ecra.definePosicaoCursor(painel_rectangulo_l0,painel_rectangulo_c0))
        ecra.desenhaRectangulo(painel_rectang_num_linhas,painel_rectang_num_colunas);

}

string RepresentaFabrica::printInformacaoFabrica() {

    ecra.limpaBuffer(fabrica_area_l0,fabrica_area_c0,fabrica_area_l1,fabrica_area_c1);

    istringstream iss_mapa_fabrica(fabrica_ref.obtemTerrenosString());
    string linha_mapa_fabrica;
    for (int nl=fabrica_area_l0; nl<=fabrica_area_l1; ++nl) {
        getline(iss_mapa_fabrica, linha_mapa_fabrica);
        ecra.definePosicaoCursor(nl, fabrica_area_c0);
        ecra.escreveTexto(linha_mapa_fabrica);
    }

    ecra.limpaBuffer(painel_area_l0,painel_area_c0,painel_area_l1,painel_area_c1);

    if (ecra.definePosicaoCursor(painel_area_l0, painel_area_c0))
        ecra.escreveTexto("Instante: " + to_string(fabrica_ref.obtemInstante()));
    if (ecra.definePosicaoCursor(painel_area_l0+1, painel_area_c0))
        ecra.escreveTexto("Creditos: " + to_string(fabrica_ref.obtemNumCreditos()));
    if (ecra.definePosicaoCursor(painel_area_l0+2, painel_area_c0))
        ecra.escreveTexto("Maquinas: " + to_string(fabrica_ref.obtemNumMaquinas()));
    if (ecra.definePosicaoCursor(painel_area_l0+3, painel_area_c0))
        ecra.escreveTexto("Engenheiros: " + to_string(fabrica_ref.obtemNumEngenheiros()));
    if (ecra.definePosicaoCursor(painel_area_l0+5, painel_area_c0))
        ecra.escreveTexto("No ultimo instante: ");

    //DUMMY
    istringstream iss(fabrica_ref.resumoUltimoInstante());
    string texto;
    int i = 6;
    while (getline(iss, texto)){
        if (ecra.definePosicaoCursor(painel_area_l0+(i++), painel_area_c0+1))
            ecra.escreveTexto("* " + texto);
    }


    return ecra.bufferParaString();
}






