//
// Created by miguel on 15/11/2026.
//

#include "CmdEstado.h"
Comando::OutputComando CmdEstado::executa(SimuladorFabrica& simulador_ref, const string& argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    escreveOutput(false, pfab->obtemInfoCompleta());
    return obtemOutput();
}

string CmdEstado::ajuda(bool ajuda_completa) const {

    if (!ajuda_completa) {
        return "estado";
    }

    return "Ajuda - Comando 'estado'\n"
           "\tApresenta o estado atual da fabrica,\n"
           "\tas maquinas, os engenheiros e os itens exportados.\n"
           "\tUtilizacao: estado\n";
}