//
// Created by miguel on 18/10/2026.
//

#include "InterfaceUtilizador.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include "Settings.h"
#include "Ecra.h"
#include "Simulador.h"

InterfaceUtilizador::InterfaceUtilizador(Simulador &simulador, bool layout_horizontal)
        : simulador_ref(simulador), layout_horizontal(layout_horizontal)
        , fabrica_area_l0(0), fabrica_area_c0(0), fabrica_area_l1(0), fabrica_area_c1(0)
        , painel_area_l0(0), painel_area_c0(0), painel_area_l1(0), painel_area_c1(0) {}


bool InterfaceUtilizador::correSimulacao() {
    
    cout << "#####################################################################" << endl;
    cout << "##################  SIMULADOR DE FABRICA EM MARTE  ##################" << endl;
    cout << "#####################################################################" << endl;
    cout << endl << "> Insira comando 'fabrica <linhas> <colunas>' ou 'carrega <caminho_ficheiro_mapa>' para começar" << endl;
    cout << "> Escreva 'ajuda' para ver a lista de comandos" << endl;
    cout << "> Escreva 'fim' para terminar a qualquer momento" << endl;


    string input;
    string command;
    bool existe_fabrica = false;

    while (true) {
        cout << endl << ">>> ";
        getline(cin, input);
        istringstream iss_input(input);
        iss_input >> command;

        try{

            if( command == "fabrica") {
                if (existe_fabrica) {
                    cout << "FALHOU: Já existe uma fabrica associada ao simulador" << endl;
                }else{
                    int linhas;
                    int colunas;

                    if (!(iss_input >> linhas) || !(iss_input >> colunas)) {
                        cout << "[FALHOU] linhas e colunas devem ser valores inteiros entre 1 e 26" << endl;
                        continue;
                    }

                    int res = simulador_ref.criaFabrica(linhas, colunas);
                    switch(res) {
                        case 1:
                            cout << "[FALHOU] Número de linhas fora do intervalo de valores válidos " << endl;
                            break;
                        case 2:
                            cout << "[FALHOU] Número de colunas fora do intervalo de valores válidos " << endl;
                            break;
                        case 3:
                            cout << "[FALHOU] Número de posições geradas inferior à quantidade de depositos + crateras" << endl;
                            break;
                        default:
                            existe_fabrica = true;
                            preparaInterfaceGrafica();
                            cout << printInformacaoFabrica();
                            cout << endl << "[SUCESSO] Fabrica criada!" << endl;
                            break;
                    }
                }
            }

            else if( command == "carrega") {
                if (existe_fabrica) {
                    cout << "FALHOU: Já existe uma fabrica associada ao simulador" << endl;
                }else{
                    string nome_ficheiro;
                    iss_input >> nome_ficheiro;
                    int res = simulador_ref.carregaFabrica(nome_ficheiro);
                    switch(res) {
                        case 1:
                            cout << "[FALHOU] Erro ao tentar abrir o ficheiro da fabrica" << endl;
                            break;
                        case 2:
                            cout << "[FALHOU] Erro ao ler o ficheiro da fabrica - o número de linhas declaradas é inválido " << endl;
                            break;
                        case 3:
                            cout << "[FALHOU] Erro ao ler o ficheiro da fabrica - o número de linhas declaradas é inválido" << endl;
                            break;
                        case 4:
                            cout << "[FALHOU] Erro ao ler o ficheiro da fabrica - o mapa de fábrica tem menos linhas que as declaradas" << endl;
                            break;
                        case 5:
                            cout << "[FALHOU] Erro ao ler o ficheiro da fabrica: número de colunas lidas diferente das declaradas" << endl;
                            break;
                        case 6:
                            cout << "[FALHOU] Erro ao ler o ficheiro da fabrica: carater inválido no mapa" << endl;
                            break;
                        default:
                            existe_fabrica = true;
                            preparaInterfaceGrafica();
                            cout << printInformacaoFabrica();
                            cout << endl << "[SUCESSO] Fabrica criada!" << endl;
                            break;
                    }
                }
            }

            else if(command == "lposicao"){
                if (!existe_fabrica){
                    cout << "FALHOU: Crie ou Carregue um fabrica antes de invocar este comando" << endl;
                }else {
                    string pos;
                    int raio = 0;
                    iss_input >> pos;
                    iss_input >> raio;

                    if (pos.length() == 2 && raio >= 0)
                        cout << obtemLPosicao(pos, raio);
                    else
                        cout << "[FALHOU] ERRO - formato de comando invalido:  lposicao <l><c>" << endl;
                }
            }

            else if (command == "fim") {
                break;
            }

            else {
                cout << "[FALHOU] Comando desconhecido" << endl;
            }

        }catch (std::invalid_argument const& ex) {
            cout << "[ERRO: ARG. INVÁLIDOS] " << ex.what();
        }

    }

    cout << "### FIM DO PROGRAMA ###" << endl;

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






