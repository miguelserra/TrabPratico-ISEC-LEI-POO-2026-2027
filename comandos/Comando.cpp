//
// Created by miguel on 15/11/2026.
//

#include "Comando.h"

Comando::Comando() : linha(-1), coluna(-1){}

void Comando::escreveOutput( bool sucesso, string msg_erro ) {
    resultado.escreve(sucesso, msg_erro);
}

Comando::OutputComando Comando::obtemOutput() {
    return resultado;
}


int Comando::processaInput( Fabrica*& pfab_ref, const string& posicao ) {

    linha = posicao.at(0) - 'a';
    coluna = posicao.at(1) - 'a';

    if ( posicao.length() != 2 ) {
        return 1;
    }

    if ( linha < 0 || linha >= pfab_ref->obtemNumLinhas() || coluna < 0 || coluna >= pfab_ref->obtemNumColunas() ){
        return 1;
    }

    if ( !pfab_ref->obtemTerrenoAceitaMaquinas(linha, coluna) ) {
        return 2;
    }

    return 0;
}

int Comando::obtemLinhaInput() const    { return linha; }
int Comando::obtemColunaInput() const   { return coluna; }

