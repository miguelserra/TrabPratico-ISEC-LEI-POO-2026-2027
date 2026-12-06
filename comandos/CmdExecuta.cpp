//
// Created by miguel on 06/12/2026.
//

#include "CmdExecuta.h"
#include <fstream>
#include "InterfaceControlo.h"

Comando::OutputComando CmdExecuta::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    istringstream iss_args(argumentos);
    string nome_ficheiro;
    if (!(iss_args >> nome_ficheiro)) {
        escreveOutput(false,"[FALHOU] Erro ao tentar ler o nome do ficheiro de comandos");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////


    ifstream fs;
    fs.open(nome_ficheiro);

    if (!fs.good()){
        escreveOutput(false,"[FALHOU] Erro ao tentar abrir o ficheiro de comandos");
        return obtemOutput();
    }


    ostringstream buffer_output;
    string linha_de_texto;

    while (getline(fs, linha_de_texto)) {

        Comando::OutputComando resposta_cmd = InterfaceControlo::processaComando(simulador_ref, linha_de_texto);

        buffer_output << resposta_cmd.obterMsg() << endl;

        if (resposta_cmd.obtemFlagTerminarPrograma()) {
            escreveOutput(true, buffer_output.str(), true);
            return obtemOutput();
        }
    }

    escreveOutput( true , buffer_output.str() , false);
    return obtemOutput();
}



string CmdExecuta::ajuda(bool ajuda_completa) const {
    string ajuda_base = "executa <nome-do-ficheiro>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'executa' - Executa, linha-a-linha, os comandos de fabrica no ficheiro indicado." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nome-do-ficheiro> - script batch de comandos de fabrica"<<endl;
    output << "\texemplo: " << endl;
    output << "\t\texecuta teste1.txt"<<endl;

    return output.str();
}