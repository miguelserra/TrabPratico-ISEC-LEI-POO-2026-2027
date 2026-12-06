//
// Created by miguel on 15/11/2026.
//

#include "CmdLPosicao.h"

#include <iomanip>
#include <iostream>

Comando::OutputComando CmdLPosicao::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    // VALIDACA0  ////////////////////////////////////////////////////////////////////////

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    // VALIDACA0 ARGS ////////////////////////////////////////////////////////////////////////////////////////

    istringstream iss_args(argumentos);
    int raio = 0;

    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] =coord_out_byref;


    iss_args >> ws; //elimina espacos em branco no inico

    //Verifica validade do arg relativo ao raio
    if (!iss_args.eof() && !(iss_args >> raio)) {
        escreveOutput(false, "[FALHOU] Raio invalido");
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    if (raio < 0) {
        escreveOutput(false,"[FALHOU] Raio deve ser igual ou maior que zero");
        return obtemOutput();
    }


    // PROCEDIMENTO  ////////////////////////////////////////////////////////////////////////

    ostringstream output;

    string headers[] = {
        "Posicao", "Tipo de Terreno", "Materia Prima", "Maquina", "Lista Itens", "Tempo fim op.",
        "Direcao", "Engenheiros", "Melhorias/Perda"
    };

    int larg_cols[] = {7, 20, 14, 16, 25, 14, 10, 11, 20};

    string linha_div = "+";
    for (int largura : larg_cols) {
        linha_div += string(largura + 2, '-') + "+";
    }
    output << endl << linha_div << endl;

    // PRIMEIRA LINHA DA TABELA ------------------------------
    for (int i = 0; i < 9; ++i) {
        output << "| " << setw(larg_cols[i]) << left << headers[i] << " ";
    }

    output << "|" << endl;
    output << linha_div << endl;

    // PERCORRRE POSIÇOES -------------------------------
    for (int i = -raio; i <= raio; ++i) {
        //testa
        if (linha + i < 0 || linha + i > pfab->obtemNumLinhas() - 1)  {   continue;   }

        for (int j = -raio; j <= raio; ++j) {
            //testa
            if (coluna + j < 0 || coluna + j > pfab->obtemNumColunas() - 1) {   continue;   }

            string posicao;
            posicao += char('a' + linha + i);
            posicao += char('a' + coluna + j);

            if (i == 0 && j == 0) { posicao += " *"; } //para assinalar a posiçao centrla

            output << "| " << setw(larg_cols[0]) << left << posicao << " ";

            istringstream iss_info_posicao( pfab->obtemInfoCompletaPosicao(linha+i, coluna+j) );

            // OUTRAS COLS
            for (int k = 1; k < 9; ++k) {
                string campo;
                if (!getline(iss_info_posicao, campo)) { campo = "N/A"; }
                output << "| " << setw(larg_cols[k]) << left << campo << " ";
            }

            output << "|" << endl;
        }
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

