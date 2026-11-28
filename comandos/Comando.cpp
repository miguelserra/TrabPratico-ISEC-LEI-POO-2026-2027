//
// Created by miguel on 15/11/2026.
//

#include "Comando.h"

Comando::Comando() : linha(-1), coluna(-1){}

void Comando::escreveOutput(bool sucesso, string msg_erro) {
    resultado.escreve(sucesso, msg_erro);
}

Comando::OutputComando Comando::obtemOutput() {
    return resultado;
}


int Comando::processaInput(Fabrica*& pfab_ref, const string&  posicao) {

    posicao_str = posicao;
    linha = posicao_str.at(0) - 'a';
    coluna = posicao_str.at(1) - 'a';

    if (posicao_str.length() != 2) {
        return 1;
    }

    if (linha < 0 || linha >= pfab_ref->obtemNumLinhas() || coluna < 0 || coluna >= pfab_ref->obtemNumColunas()){
        return 1;
    }

    if (pfab_ref->obtemTipoTerrenoPosicao(linha, coluna) == '#') { //cratera
        return 2;
    }

    return 0;
}

int Comando::obtemLinhaInput() const { return linha; }
int Comando::obtemColunaInput() const { return coluna; }

