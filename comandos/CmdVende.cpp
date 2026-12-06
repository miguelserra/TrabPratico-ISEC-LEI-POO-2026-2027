//
// Created by miguel on 15/11/2026.
//

#include "CmdVende.h"

Comando::OutputComando CmdVende::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    string texto_a_mais;

    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] =coord_out_byref;

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    if ( !pfab->vendeMaquina(linha, coluna) ) {
        escreveOutput(false,"[FALHA] Falha ao tentar vender a maquina");
    }else {
        escreveOutput(true,"[SUCESSO] Maquina vendida");
    }

    return obtemOutput();
}

string CmdVende::ajuda(bool ajuda_completa) const {

    string ajuda_base = "vende <lc>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'vende' - Vende a máquina que se encontra na posição indicada." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tvende ce"<<endl;

    return output.str();
}
