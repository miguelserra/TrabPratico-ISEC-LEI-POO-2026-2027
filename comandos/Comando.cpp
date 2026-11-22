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

bool Comando::validaInputPosicao(Fabrica*& pfab_ref) {

    if (posicao_str.length() != 2) {
        return false;
    }

    if (linha < 0 || linha >= pfab_ref->obtemNumLinhas() || coluna < 0 || coluna >= pfab_ref->obtemNumColunas()){
        return false;
    }

    if (pfab_ref->obtemPosicaoFabrica(linha, coluna)->obtemTipoTerreno() == '#') { //cratera
        return false;
    }

    return true;
}

void Comando::trataInputPosicao(const string& posicao) {
    posicao_str = posicao;
    linha = posicao_str.at(0) - 'a';
    coluna = posicao_str.at(1) - 'a';
}

int Comando::obtemLinhaInput() {
    return linha;
}

int Comando::obtemColunaInput() {
    return coluna;
}

