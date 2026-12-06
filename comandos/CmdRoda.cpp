//
// Created by miguel on 15/11/2026.
//

#include "CmdRoda.h"

Comando::OutputComando CmdRoda::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    string dir;


    pair<int, int> coord_out_byref;
    if (!processaInputPosicao(pfab, iss_args, coord_out_byref) ) { return obtemOutput(); }
    auto [linha, coluna] = coord_out_byref;

    iss_args >> dir;
    //usei string para contemplar input multi caracter
    if (dir != "c" && dir != "b" && dir != "e" && dir != "d") {
        escreveOutput(false,"[FALHOU] Direcao de saida invalida");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    /////////////////////////////////////////////////////////////////////////////////////////////////7

    if (!pfab->rodaMaquina(dir[0], linha, coluna)) {
        escreveOutput(false,"[FALHA] Falha ao tentar rodar a maquina");
        return obtemOutput();
    }

    escreveOutput(true,"[SUCESSO] Maquina rodada");
    return obtemOutput();

}

string CmdRoda::ajuda(bool ajuda_completa) const {

    string ajuda_base = "roda <lc> <dir>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'roda' - Muda a direção de saída da maquina que se encontra na posição indicada." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<lc> - caracteres da linha e coluna"<<endl;
    output << "\t\t<dir> - caracter da direcao de saida (c,b,e,d)"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\troda ce b"<<endl;

    return output.str();
}
