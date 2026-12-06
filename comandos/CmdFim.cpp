//
// Created by miguel on 15/11/2026.
//

#include "CmdFim.h"

Comando::OutputComando CmdFim::executa(SimuladorFabrica&, const string& argumentos) {

    istringstream iss_args(argumentos);

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    escreveOutput(true, "Programa a terminar...", true);
    return obtemOutput();

}

string CmdFim::ajuda(bool ajuda_completa) const {

    string ajuda_base = "fim";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Fim - Comando 'fim' - Termina o programa" << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;

    return output.str();
}