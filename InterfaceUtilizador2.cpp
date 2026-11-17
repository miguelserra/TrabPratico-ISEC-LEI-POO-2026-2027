//
// Created by miguel on 18/10/2026.
//

#include "InterfaceUtilizador2.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include "Settings.h"
#include "Ecra.h"
#include "Simulador.h"
#include "comandos/Comando.h"
#include "comandos/InterfaceControlo.h"

InterfaceUtilizador::InterfaceUtilizador(Simulador& simulador, bool layout_horizontal)
        : simulador_ref(simulador), layout_horizontal(layout_horizontal)
        , fabrica_area_l0(0), fabrica_area_c0(0), fabrica_area_l1(0), fabrica_area_c1(0)
        , painel_area_l0(0), painel_area_c0(0), painel_area_l1(0), painel_area_c1(0) {}


bool InterfaceUtilizador::inicia() {
    
    cout << "#####################################################################" << endl;
    cout << "##################  SIMULADOR DE FABRICA EM MARTE  ##################" << endl;
    cout << "#####################################################################" << endl;
    cout << endl << "> Insira comando 'fabrica <linhas> <colunas>' ou 'carrega <caminho_ficheiro_mapa>' para começar" << endl;
    cout << "> Escreva 'ajuda' para ver a lista de comandos" << endl;
    cout << "> Escreva 'fim' para terminar a qualquer momento" << endl;

    string input_utilizador;
    string comando_nome;
    string comando_args;
    string comando_resposta;

    while (true) {

        cout << endl << ">>> ";
        getline(cin, input_utilizador);
        istringstream iss_input(input_utilizador);

        iss_input >> comando_nome;
        if (comando_nome == "fim") {
            break;
        }


        getline(iss_input, comando_args);
        Comando* comando = InterfaceControlo::obtemComando(comando_nome);
        if (comando == nullptr) {
            cout << "[FALHOU] Comando desconhecido"<< endl;
            continue;
        }

        Comando::OutputComando resposta = comando->executa(simulador_ref, comando_args);

        if (resposta.teveSucesso()) {
            preparaInterfaceGrafica();
            cout << printInformacaoFabrica();
            cout << endl << resposta.obterMsg() << endl;
        }else {
            cout << resposta.obterMsg() << endl;
        }
    }

    return true;

}

void InterfaceUtilizador::preparaInterfaceGrafica() {

    int fabrica_area_num_linhas = simulador_ref.obtemNumLinhas() - 1;
    int fabrica_area_num_colunas = simulador_ref.obtemNumColunas() - 1;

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
        ecra.desenhaRegua(simulador_ref.obtemNumColunas(), true);

    //regua vertical
    if (ecra.definePosicaoCursor( fabrica_area_l0, fabrica_area_c0-2))
        ecra.desenhaRegua(simulador_ref.obtemNumLinhas(), false);

    //rcetangulo da painel
    if (ecra.definePosicaoCursor(painel_rectangulo_l0,painel_rectangulo_c0))
        ecra.desenhaRectangulo(painel_rectang_num_linhas,painel_rectang_num_colunas);
}


string InterfaceUtilizador::printInformacaoFabrica() {

    ecra.limpaBuffer(fabrica_area_l0,fabrica_area_c0,fabrica_area_l1,fabrica_area_c1);

    istringstream iss_mapa_fabrica(simulador_ref.obtemTerrenosString());
    string linha_mapa_fabrica;
    for (int nl=fabrica_area_l0; nl<fabrica_area_l1; ++nl) {
        getline(iss_mapa_fabrica, linha_mapa_fabrica);
        ecra.definePosicaoCursor(nl, fabrica_area_c0);
        ecra.escreveTexto(linha_mapa_fabrica);
    }

    ecra.limpaBuffer(painel_area_l0,painel_area_c0,painel_area_l1,painel_area_c1);

    if (ecra.definePosicaoCursor(painel_area_l0, painel_area_c0))
        ecra.escreveTexto("Instante: " + to_string(simulador_ref.obtemInstante()));
    if (ecra.definePosicaoCursor(painel_area_l0+1, painel_area_c0))
        ecra.escreveTexto("Creditos: " + to_string(simulador_ref.obtemNumCreditos()));
    if (ecra.definePosicaoCursor(painel_area_l0+2, painel_area_c0))
        ecra.escreveTexto("Maquinas: " + to_string(simulador_ref.obtemNumMaquinas()));
    if (ecra.definePosicaoCursor(painel_area_l0+3, painel_area_c0))
        ecra.escreveTexto("Engenheiros: " + to_string(simulador_ref.obtemNumEngenheiros()));
    if (ecra.definePosicaoCursor(painel_area_l0+5, painel_area_c0))
        ecra.escreveTexto("No ultimo instante: ");

    //DUMMY
    istringstream iss(simulador_ref.resumoUltimoInstante());
    string texto;
    int i = 6;
    while (getline(iss, texto)){
        if (ecra.definePosicaoCursor(painel_area_l0+(i++), painel_area_c0+1))
            ecra.escreveTexto("* " + texto);
    }

    return ecra.bufferParaString();
}

string InterfaceUtilizador::obtemLPosicao(const string posicao, int n) {

    if (posicao.length() != 2) throw invalid_argument("LPosicao --> Posicao inserida é invalida");
    if (n<0) throw invalid_argument("LPosicao --> Parametro [n] deve ter um valor positivo ou zero (default)");

    int linha = posicao.at(0) - 'a';
    int coluna = posicao.at(1) - 'a';


    ostringstream output;

    output << endl << "+---------+------------------+------------------+" << endl;
    output << "| Posicao | Tipo de Terreno  | Matéria Prima    |" << endl;
    output << "+---------+------------------+------------------+" << endl;

    bool existem_posicoes_validas = false;
    for (int i=-n; i<=n; ++i) {

        if (linha + i < 0 || linha + i > simulador_ref.obtemNumLinhas() - 1)
            continue;

        for (int j=-n; j<=n; ++j) {

            if (coluna + j < 0 || coluna + j > simulador_ref.obtemNumColunas() - 1)
                continue;

            if (i==0 && j == 0) {
                output << "|   " << (char)('a'+linha+i) << (char)('a'+coluna+j) << setw(4) << left << " *";
            }else {
                output << "|   " << (char)('a'+linha+i) << setw(5) << left << (char)('a'+coluna+j);
            }

            istringstream iss_info_posicao(simulador_ref.obtemInfoCompletaPosicao(linha+i, coluna+j));
            string linha_info_posicao;

            for (int k=0; k<2; ++k) {
                getline(iss_info_posicao, linha_info_posicao);
                output << "| " << setw(17) << left << linha_info_posicao;
            }

            output << "|" << endl;
            existem_posicoes_validas = true;
        }
    }


    if (!existem_posicoes_validas){
        output << "|" << setw(63) << right << "|" << endl;
        output << "|" << setw(62) <<"*** PESQUISA NAO DEVOLVEU POSICOES VALIDAS ***         " << "|" << endl;
        output << "|" << setw(63) << right << "|" << endl;
    }

    output << "+---------+------------------+------------------+" << endl;



    return output.str();

}






