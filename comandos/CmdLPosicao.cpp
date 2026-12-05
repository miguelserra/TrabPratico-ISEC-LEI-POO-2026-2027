//
// Created by miguel on 15/11/2026.
//

#include "CmdLPosicao.h"

#include <iomanip>
#include <iostream>

Comando::OutputComando CmdLPosicao::executa(Fabrica *&pfab_ref, const string &argumentos) {

    // VALIDACA0  ////////////////////////////////////////////////////////////////////////

    if (!verificaFabricaCriada(pfab_ref)) { return obtemOutput(); }

    // VALIDACA0 ARGS ////////////////////////////////////////////////////////////////////////////////////////

    istringstream iss_args(argumentos);
    int raio = 0;

    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab_ref, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] =coord_out_byref;

    iss_args >> raio;
    if (raio < 0) {
        escreveOutput(false,"[FALHOU] Raio deve ser igual ou maior que zero");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    iss_args >> ws; //elimina espacos em branco no inico

    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    ostringstream output;

    string linha_div  = "+---------+------------------+------------------+---------------+-------------+---------------+";

    output << endl << linha_div << endl;
    output << "| Posicao | Tipo de Terreno  | Matéria Prima    | Maquina       | Lista Itens | Tempo fim op. |" << endl;
    output << linha_div << endl;

    bool existem_posicoes_validas = false;
    for (int i=-raio; i<=raio; ++i) {

        if (linha + i < 0 || coluna + i > pfab_ref->obtemNumLinhas() - 1)
            continue;

        for (int j=-raio; j<=raio; ++j) {

            if (coluna + j < 0 || coluna + j > pfab_ref->obtemNumColunas() - 1)
                continue;

            if (i==0 && j == 0) {
                output << "|   " << (char)('a'+linha+i) << (char)('a'+coluna+j) << setw(4) << left << " *";
            }else {
                output << "|   " << (char)('a'+linha+i) << setw(5) << left << (char)('a'+coluna+j);
            }

            istringstream iss_info_posicao(pfab_ref->obtemInfoCompletaPosicao(linha+i, linha+j));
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

    output << linha_div << endl;

    escreveOutput(true,output.str());
    return obtemOutput();
}


string CmdLPosicao::ajuda(bool ajuda_completa) const {

    string ajuda_base = "lposicao <lc> [n]";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'lposicao' - Mostra a informação da posição indicada (e vizinhas)." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\t\t[n] - mostra a informação de todas as posições dentro do quadrado de raio n centrado em lc (0 por omissao)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tlposicao df 2"<<endl;

    return output.str();
}

