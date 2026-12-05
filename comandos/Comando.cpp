//
// Created by miguel on 15/11/2026.
//

#include "Comando.h"

void Comando::escreveOutput( bool deve_imprimir_fab, string msg_output, bool terminar_programa) {
    resultado.escreve(deve_imprimir_fab, msg_output, terminar_programa);
}

Comando::OutputComando Comando::obtemOutput() {
    return resultado;
}

bool Comando::verificaFabricaCriada(Fabrica* pfab) {
    if (pfab == nullptr) {
        escreveOutput(false,msg_falha_fabrica_null);
        return false;
    }
    return true;
}


bool Comando::verificaTextoAMais(istringstream& iss_args) {

    iss_args >> ws; //elimina espacos em branco no inico
    string texto_a_mais;
    if (iss_args >> texto_a_mais) {
        escreveOutput(false, msg_falha_demasiados_args);
        return false;
    }
    return true;
}


bool Comando::processaInputPosicao(Fabrica*& pfab_ref, istringstream& iss_args, pair<int, int>& coordenadas_output_byref) {

    string posicao;

    iss_args >> ws; //elimina espacos em branco no inico
    iss_args >> posicao;

    if (posicao.length() != 2) {
        escreveOutput(false, msg_falha_pos_fabrica_invalida);
        return false;
    }

    int linha = posicao.at(0) - 'a';
    int coluna = posicao.at(1) - 'a';
    if ( linha < 0 || linha >= pfab_ref->obtemNumLinhas() || coluna < 0 || coluna >= pfab_ref->obtemNumColunas() ){
        escreveOutput(false,msg_falha_pos_fabrica_invalida);
        return false;
    }

    coordenadas_output_byref = {linha, coluna};
    return true;
}

