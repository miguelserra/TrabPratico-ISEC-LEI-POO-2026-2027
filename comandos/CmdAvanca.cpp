//
// Created by miguel on 15/11/2026.
//

#include "CmdAvanca.h"

Comando::OutputComando CmdAvanca::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (pfab == nullptr) {
        escreveOutput(false,msg_falha_fabrica_null);
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    int instantes = 1;
    string texto_a_mais;

    iss_args >> ws; //elimina espacos em branco no inico

    if ( !iss_args.eof() && (!(iss_args >> instantes) || instantes < 1) ) {
        escreveOutput(false,"[FALHOU] Numero ou formato de instantes introduzido invalido");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    ostringstream output;
    for (int t=0; t<instantes; ++t) {
        output << pfab->avancaInstante();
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
