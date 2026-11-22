//
// Created by miguel on 15/11/2026.
//

#include "CmdLPosicao.h"

#include <iomanip>
#include <iostream>

Comando::OutputComando CmdLPosicao::executa(Fabrica *&pfab_ref, const string &argumentos) {

    //VALIDACA0  ////////////////////////////////////////////////////////////////////////
    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    string posicao;
    string texto_a_mais;
    int raio = 0;
    iss_args >> posicao;
    iss_args >> raio;

    if (processaInput(pfab_ref, posicao) != 0) {
        escreveOutput(false,"[FALHOU] Posicao de fabrica invalida");
        return obtemOutput();
    }

    if (raio < 0) {
        escreveOutput(false,"[FALHOU] Raio deve ser maior que zero");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    ostringstream output;

    string linha_div  = "+---------+------------------+------------------+---------------+-------------+---------------+";

    output << endl << linha_div << endl;
    output << "| Posicao | Tipo de Terreno  | Matéria Prima    | Maquina       | Lista Itens | Tempo fim op. |" << endl;
    output << linha_div << endl;

    bool existem_posicoes_validas = false;
    for (int i=-raio; i<=raio; ++i) {

        if (obtemLinhaInput() + i < 0 || obtemColunaInput() + i > pfab_ref->obtemNumLinhas() - 1)
            continue;

        for (int j=-raio; j<=raio; ++j) {

            if (obtemColunaInput() + j < 0 || obtemColunaInput() + j > pfab_ref->obtemNumColunas() - 1)
                continue;

            if (i==0 && j == 0) {
                output << "|   " << (char)('a'+obtemLinhaInput()+i) << (char)('a'+obtemColunaInput()+j) << setw(4) << left << " *";
            }else {
                output << "|   " << (char)('a'+obtemLinhaInput()+i) << setw(5) << left << (char)('a'+obtemColunaInput()+j);
            }

            istringstream iss_info_posicao(pfab_ref->obtemInfoCompletaPosicao(obtemLinhaInput()+i, obtemLinhaInput()+j));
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


string CmdLPosicao::ajuda() const {
    return "";
}
