//
// Created by miguel on 18/10/2026.
//

#include "SimuladorFabrica.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include "../Settings.h"
#include "../ecra/Ecra.h"
#include "../fabrica/Fabrica.h"
#include "../comandos/Comando.h"
#include "../comandos/InterfaceComandos.h"


SimuladorFabrica::SimuladorFabrica( bool layout_horizontal )
    : pfabrica( nullptr ), layout_horizontal( layout_horizontal ), fabrica_div{}, painel_div{} {}


SimuladorFabrica::~SimuladorFabrica() {
    delete pfabrica;
    for (auto& [nome, pfab] : map_fabricas_guardadas) {
        delete pfab;
    }
}


void SimuladorFabrica::inicia() {
    cout << "#####################################################################" << endl;
    cout << "##################  SIMULADOR DE FABRICA EM MARTE  ##################" << endl;
    cout << "#####################################################################" << endl;
    cout << endl << "> Insira comando 'fabrica <linhas> <colunas>' ou 'carrega <caminho_ficheiro_mapa>' para começar" << endl;
    cout << "> Escreva 'ajuda' para ver a lista de comandos" << endl;
    cout << "> Escreva 'fim' para terminar a qualquer momento" << endl;

    while ( true ) {
        string input_utilizador;
        cout << endl << ">>> ";
        if ( !getline( cin, input_utilizador ) )  { return; }
        if ( executaComando( input_utilizador ) )       { return; }
    }
}

void SimuladorFabrica::criaFabrica( Fabrica* pfab_nova ) {
    if ( pfabrica == pfab_nova ) { return; } //mema fabrica

    //se nao é a mesma (ou nullptr), apaga da mem e aponta para a nova
    delete pfabrica;
    pfabrica = pfab_nova;
}

bool SimuladorFabrica::gravaFabrica( const string& nome ) {
    Fabrica* psalvaguarda = new Fabrica( *pfabrica );

    auto it = map_fabricas_guardadas.find( nome );
    if ( it != map_fabricas_guardadas.end() ) {
        delete it->second;
        it->second = psalvaguarda;
        return true;
    }

    map_fabricas_guardadas.insert( {nome, psalvaguarda} );
    return false;

}


bool SimuladorFabrica::recuperaFabrica(const string& nome) {

    auto it = map_fabricas_guardadas.find( nome );

    if ( it == map_fabricas_guardadas.end() ) { return false; }

    criaFabrica( new Fabrica( *it->second ) );

    return true;
}

Fabrica* SimuladorFabrica::obtemPtrFabrica() {
    return pfabrica;
}

void SimuladorFabrica::atualizaEcra() {
    if ( pfabrica == nullptr ) { return; }
    preparaInterfaceGrafica();
    cout << printInformacaoFabrica() << endl;
}

bool SimuladorFabrica::executaComando( const string& texto ) {
    Comando::OutputComando resposta_cmd = InterfaceComandos::processaComando( *this, texto );

    if ( resposta_cmd.obtemFlagTerminarPrograma() ) {
        cout << resposta_cmd.obterMsg() << endl;
        return true;
    }

    if ( resposta_cmd.deveImprimirFabrica() ) {
        atualizaEcra();
    }

    if ( !resposta_cmd.obterMsg().empty() ) {
        cout << resposta_cmd.obterMsg() << endl;
    }

    return false;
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
    painel_div.num_linhas = PAINEL_NUM_LINHAS + PADDING * 2;
    painel_div.num_colunas = PAINEL_NUM_COLUNAS + PADDING * 2;

    fabrica_div.l0 = FABRICA_RECTANG_L0 + PADDING + 1;
    fabrica_div.c0 = FABRICA_RECTANG_C0 + PADDING + 2;
    fabrica_div.l1 = fabrica_div.l0 + fabrica_div.num_linhas_eff;
    fabrica_div.c1 = fabrica_div.c0 + fabrica_div.num_colunas_eff;

    //calculo da posiçao do painel e define tamnho do painel com espaço livre
    int min_linhas = fabrica_div.num_linhas > painel_div.num_linhas ? fabrica_div.num_linhas : painel_div.num_linhas;
    int min_cols = fabrica_div.num_colunas > painel_div.num_colunas ? fabrica_div.num_colunas : painel_div.num_colunas;

    int ecra_num_linhas = min_linhas + PADDING;
    int ecra_num_colunas = min_cols + PADDING;
    painel_div.l0Borda = FABRICA_RECTANG_L0;
    painel_div.c0Borda = FABRICA_RECTANG_C0;

    if ( layout_horizontal ) {
        painel_div.c0Borda += fabrica_div.num_colunas + GRELHA_ESPACAMENTO;
        ecra_num_colunas += GRELHA_ESPACAMENTO + PAINEL_NUM_COLUNAS + PADDING * 2;
    }
    else {
        painel_div.l0Borda += fabrica_div.num_linhas + GRELHA_ESPACAMENTO;
        ecra_num_linhas += GRELHA_ESPACAMENTO + PAINEL_NUM_LINHAS + PADDING * 2;
    }

    //verifica limites
    if ( ecra_num_linhas > Settings::ecra_max_linhas ) ecra_num_linhas = Settings::ecra_max_linhas;
    if ( ecra_num_colunas > Settings::ecra_max_colunas ) ecra_num_colunas = Settings::ecra_max_colunas;

    //pontos extremos do painel para escrita
    painel_div.l0 = painel_div.l0Borda + PADDING;
    painel_div.c0 = painel_div.c0Borda + PADDING + 1;
    painel_div.l1 = painel_div.l0Borda + painel_div.num_linhas - PADDING - 2;
    painel_div.c1 = painel_div.c0Borda + painel_div.num_colunas - PADDING - 2;

    //prepara ecra
    ecra.resize( ecra_num_linhas, ecra_num_colunas );

    //rectangulo da fabrica
    if ( ecra.definePosicaoCursor( FABRICA_RECTANG_L0, FABRICA_RECTANG_C0 ) )
        ecra.desenhaRectangulo( fabrica_div.num_linhas, fabrica_div.num_colunas );

    //regua horizontal
    if ( ecra.definePosicaoCursor( fabrica_div.l0 - 1, fabrica_div.c0 ) )
        ecra.desenhaRegua( pfabrica->obtemNumColunas(), true );

    //regua vertical
    if ( ecra.definePosicaoCursor( fabrica_div.l0, fabrica_div.c0 - 2 ) )
        ecra.desenhaRegua( pfabrica->obtemNumLinhas(), false );

    //rcetangulo da painel
    if ( ecra.definePosicaoCursor( painel_div.l0Borda, painel_div.c0Borda ) )
        ecra.desenhaRectangulo( painel_div.num_linhas, painel_div.num_colunas );
}


string SimuladorFabrica::printInformacaoFabrica() {
    //MAPA DA FABRICA-------------------------------------------

    ecra.limpaBuffer( fabrica_div.l0, fabrica_div.c0,
                      fabrica_div.l1, fabrica_div.c1 );

    istringstream iss_mapa_fabrica( pfabrica->obtemMapaTerrenos() );

    string linha_mapa_fabrica;

    for ( int nl = fabrica_div.l0; nl <= fabrica_div.l1; ++nl ) {
        getline( iss_mapa_fabrica, linha_mapa_fabrica );

        ecra.definePosicaoCursor( nl, fabrica_div.c0 );
        ecra.escreveTexto( linha_mapa_fabrica );
    }

    ecra.limpaBuffer( painel_div.l0, painel_div.c0, painel_div.l1, painel_div.c1 );

    //QUANTIDADE  ---------------------------------------------

    if ( ecra.definePosicaoCursor( painel_div.l0, painel_div.c0 ) )
        ecra.escreveTexto( "Instante: " + to_string( pfabrica->obtemInstante() ) );

    if ( ecra.definePosicaoCursor( painel_div.l0 + 1, painel_div.c0 ) )
        ecra.escreveTexto( "Creditos: " + to_string( pfabrica->obtemNumCreditos() ) );

    if ( ecra.definePosicaoCursor( painel_div.l0 + 2, painel_div.c0 ) )
        ecra.escreveTexto( "Maquinas: " + to_string( pfabrica->obtemNumMaquinas() ) );

    if ( ecra.definePosicaoCursor( painel_div.l0 + 3, painel_div.c0 ) )
        ecra.escreveTexto( "Engenheiros: " + to_string( pfabrica->obtemNumEngenheiros() ) );

    if ( ecra.definePosicaoCursor( painel_div.l0 + 5, painel_div.c0 ) )
        ecra.escreveTexto( "No ultimo instante: " );

    //OUTPUTS DO ULTIMO INSTANTE ---------------------------------------------

    istringstream iss( pfabrica->resumoUltimoInstante() );

    string texto;

    int l = painel_div.l0 + 6;
    int c = painel_div.c0 + 1;

    int largura_disponivel = painel_div.c1 - c + 1;

    while ( getline( iss, texto ) && l <= painel_div.l1 ) {
        texto = "* " + texto;
        if ( ecra.definePosicaoCursor( l, c ) ) {
            ecra.escreveTexto( texto.substr( 0, largura_disponivel ) );
        }
        ++l;
    }

    return ecra.bufferParaString();
}
