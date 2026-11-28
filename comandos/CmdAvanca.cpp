//
// Created by miguel on 15/11/2026.
//

#include "CmdAvanca.h"

Comando::OutputComando CmdAvanca::executa(Fabrica *&pfab_ref, const string &argumentos) {

    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    int instantes = 0;
    string texto_a_mais;

    iss_args >> ws; //elimina espacos em branco no inico

    if ( !iss_args.eof() && !(iss_args >> instantes) ) {
        escreveOutput(false,"[FALHOU] Numero ou formato de instantes introduzido invalido");
        return obtemOutput();
    }
    instantes = instantes==0 ? 1: instantes; //se avanca veio sem args

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    for (int t=0; t<instantes; ++t) {
        output << pfab_ref->avancaInstante();
    }

    escreveOutput(true, output.str());
    return obtemOutput();
}

string CmdAvanca::ajuda(bool ajuda_completa) const {

    string ajuda_base = "avanca [n]";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'avanca' - Avança n instantes" << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t[n] - valor inteiro positivo (por defeito = 1)"<<endl;
    output << "\t\t<dir> - caracter da direcao de saida (c,b,e,d)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\troda ce b"<<endl;

    return output.str();
}
