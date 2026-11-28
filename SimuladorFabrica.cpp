//
// Created by miguel on 18/10/2026.
//

#include "SimuladorFabrica.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include "Settings.h"
#include "Ecra.h"
#include "Fabrica.h"
#include "comandos/Comando.h"
#include "comandos/InterfaceControlo.h"

SimuladorFabrica::SimuladorFabrica(bool layout_horizontal)
        : pfabrica(nullptr), layout_horizontal(layout_horizontal), fabrica_div{}, painel_div{} {}

SimuladorFabrica::~SimuladorFabrica() {
    delete pfabrica;
}


bool SimuladorFabrica::inicia() {
    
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

        Comando::OutputComando resposta = comando->executa(pfabrica, comando_args);


        //alterar aqui para ler varios comandos antes de mexer o ecra

        if (resposta.teveSucesso() && pfabrica != nullptr) { //nullptr necessario para impedir cmd ajuda de entrar
            preparaInterfaceGrafica();
            cout << printInformacaoFabrica();
            cout << endl << resposta.obterMsg() << endl;
        }else {
            cout << resposta.obterMsg() << endl;
        }

    }

    return true;

}

void SimuladorFabrica::preparaInterfaceGrafica() {

    fabrica_div.num_linhas_eff = pfabrica->obtemNumLinhas() - 1;
    fabrica_div.num_colunas_eff = pfabrica->obtemNumColunas() - 1;


    //TROCAr O CONCEITO DE RECTANGUILO PELO CONCEITO DE DIV
    //CRIAR A CLASSE DIV E TER FUNCOES QUE AJUSTAM AO CONTEUDO
    //ECRA É A DIV BASE QUE DENTRO TEM DIVS ARERA DA FABRIA E AREA DO PAINEL
    //COMEÇAR POR DIMENSIONAR A FABRICA, DEPOIS O ECRA TOTAL E POR FIM O PAINEL
    // ----->>> CRIAR A CLASS DIV NAS AUXILIARES
    //SUBSTITUIR A STRUCT ECRA_DIV PELA CLASSE E FAZER INCLUDE NO .H

    //dimensoes dos rectangulos area fabrica e do painel incluindo bordos, padding e reguas
    fabrica_div.num_linhas = fabrica_div.num_linhas_eff + (PADDING + 1) * 2;
    fabrica_div.num_colunas = fabrica_div.num_colunas_eff + (PADDING + 2) * 2;
    painel_div.num_linhas = PAINEL_NUM_LINHAS + PADDING*2 ;
    painel_div.num_colunas = PAINEL_NUM_COLUNAS + PADDING*2;

    fabrica_div.l0 = FABRICA_RECTANG_L0 + PADDING + 1;
    fabrica_div.c0 = FABRICA_RECTANG_C0 + PADDING + 2;
    fabrica_div.l1 = fabrica_div.l0 + fabrica_div.num_linhas_eff;
    fabrica_div.c1 = fabrica_div.c0 + fabrica_div.num_colunas_eff;

    //calculo da posiçao do painel e define tamnho do painel com espaço livre
    int min_linhas = fabrica_div.num_linhas > painel_div.num_linhas ?
                            fabrica_div.num_linhas : painel_div.num_linhas;
    int min_cols = fabrica_div.num_colunas > painel_div.num_colunas ?
                            fabrica_div.num_colunas : painel_div.num_colunas;

    int ecra_num_linhas = min_linhas + PADDING;
    int ecra_num_colunas = min_cols + PADDING;
    painel_div.l0Borda = FABRICA_RECTANG_L0;
    painel_div.c0Borda = FABRICA_RECTANG_C0;

    if (layout_horizontal) {
        painel_div.c0Borda += fabrica_div.num_colunas + GRELHA_ESPACAMENTO;
        ecra_num_colunas += GRELHA_ESPACAMENTO + PAINEL_NUM_COLUNAS + PADDING*2 ;
    }else {
        painel_div.l0Borda += fabrica_div.num_linhas + GRELHA_ESPACAMENTO;
        ecra_num_linhas += GRELHA_ESPACAMENTO + PAINEL_NUM_LINHAS + PADDING*2;
    }

    //verifica limites
    if (ecra_num_linhas > Settings::ecra_max_linhas)    ecra_num_linhas = Settings::ecra_max_linhas;
    if (ecra_num_colunas > Settings::ecra_max_colunas)  ecra_num_colunas = Settings::ecra_max_colunas;

    //pontos extremos do painel para escrita
    painel_div.l0 = painel_div.l0Borda + PADDING;
    painel_div.c0 = painel_div.c0Borda + PADDING + 1;
    painel_div.l1 = painel_div.num_linhas - PADDING;
    painel_div.c1 = painel_div.num_colunas - PADDING;

    //prepara ecra
    ecra.resize(ecra_num_linhas, ecra_num_colunas);

    //rectangulo da fabrica
    if (ecra.definePosicaoCursor(FABRICA_RECTANG_L0, FABRICA_RECTANG_C0))
        ecra.desenhaRectangulo(fabrica_div.num_linhas,fabrica_div.num_colunas);

    //regua horizontal
    if (ecra.definePosicaoCursor( fabrica_div.l0-1,fabrica_div.c0))
        ecra.desenhaRegua(pfabrica->obtemNumColunas(), true);

    //regua vertical
    if (ecra.definePosicaoCursor( fabrica_div.l0, fabrica_div.c0-2))
        ecra.desenhaRegua(pfabrica->obtemNumLinhas(), false);

    //rcetangulo da painel
    if (ecra.definePosicaoCursor(painel_div.l0Borda,painel_div.c0Borda))
        ecra.desenhaRectangulo(painel_div.num_linhas,painel_div.num_colunas);
}


string SimuladorFabrica::printInformacaoFabrica() {

    ecra.limpaBuffer(fabrica_div.l0,fabrica_div.c0,fabrica_div.l1,fabrica_div.c1);

    istringstream iss_mapa_fabrica(pfabrica->obtemTerrenosString());
    string linha_mapa_fabrica;
    for (int nl=fabrica_div.l0; nl<fabrica_div.l1; ++nl) {
        getline(iss_mapa_fabrica, linha_mapa_fabrica);
        ecra.definePosicaoCursor(nl, fabrica_div.c0);
        ecra.escreveTexto(linha_mapa_fabrica);
    }

    ecra.limpaBuffer(painel_div.l0,painel_div.c0,painel_div.l1,painel_div.c1);

    if (ecra.definePosicaoCursor(painel_div.l0, painel_div.c0))
        ecra.escreveTexto("Instante: " + to_string(pfabrica->obtemInstante()));
    if (ecra.definePosicaoCursor(painel_div.l0+1, painel_div.c0))
        ecra.escreveTexto("Creditos: " + to_string(pfabrica->obtemNumCreditos()));
    if (ecra.definePosicaoCursor(painel_div.l0+2, painel_div.c0))
        ecra.escreveTexto("Maquinas: " + to_string(pfabrica->obtemNumMaquinas()));
    if (ecra.definePosicaoCursor(painel_div.l0+3, painel_div.c0))
        ecra.escreveTexto("Engenheiros: " + to_string(pfabrica->obtemNumEngenheiros()));
    if (ecra.definePosicaoCursor(painel_div.l0+5, painel_div.c0))
        ecra.escreveTexto("No ultimo instante: ");

    //DUMMY
    istringstream iss(pfabrica->resumoUltimoInstante());
    string texto;
    int i = 6;
    while (getline(iss, texto)){
        if (ecra.definePosicaoCursor(painel_div.l0+(i++), painel_div.c0+1))
            ecra.escreveTexto("* " + texto);
    }

    return ecra.bufferParaString();
}







