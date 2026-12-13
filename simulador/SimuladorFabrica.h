//
// Created by miguel on 18/10/2026.
//

#ifndef SIMULADOR_NOVO_H
#define SIMULADOR_NOVO_H


#include <string>
#include "../fabrica/Fabrica.h"
#include "../ecra/Ecra.h"

using namespace std;

class SimuladorFabrica{
public:
    //there can be only one!...
    SimuladorFabrica(const SimuladorFabrica& outro) = delete;
    SimuladorFabrica& operator=(const SimuladorFabrica& outro) = delete;

    //...may it be: SimuladorFabrica!(...)
    SimuladorFabrica( bool layout_horizontal = true );
    ~SimuladorFabrica();

    void inicia();
    void criaFabrica( Fabrica* pfab_nova );
    Fabrica* obtemPtrFabrica();
    void atualizaEcra();
    bool executaComando( const string& texto );
    bool gravaFabrica( const string& nome );
    bool recuperaFabrica(const string& nome);

private:
    void preparaInterfaceGrafica();
    string printInformacaoFabrica();
    string obtemLPosicao( string posicao, int n = 0 );

private:
    const static int GRELHA_ESPACAMENTO = 1;
    const static int PADDING = 1;
    const static int FABRICA_RECTANG_L0 = 1; //linha canto sup+esq do rectangulo da fabrica
    const static int FABRICA_RECTANG_C0 = 1; //coluna canto sup+esq do rectangulo da fabrica
    const static int PAINEL_NUM_LINHAS = 12; //altura e largura do rectangulo do painel
    const static int PAINEL_NUM_COLUNAS = 40; //inclui bordo e padding - rever tamanho se necessario

    Ecra ecra;
    Fabrica* pfabrica;
    map<string, Fabrica*> map_fabricas_guardadas;

    bool layout_horizontal;

    struct ecra_div{
        int num_linhas, num_colunas;
        int num_linhas_eff, num_colunas_eff;
        int l0, c0, l1, c1;
        int l0Borda, c0Borda, l1Borda, c1Borda;
    };

    ecra_div fabrica_div;
    ecra_div painel_div;
};


#endif //SIMULADOR_NOVO_H
