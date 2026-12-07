//
// Created by miguel on 15/11/2026.
//

#include "CmdAjuda.h"

#include "InterfaceComandos.h"


Comando::OutputComando CmdAjuda::executa(SimuladorFabrica& , const string &argumentos) {

    string lista_comandos[] = {
        "fabrica", "carrega", "lposicao", "compra", "contrata", "despede", "atribui", "vende", "roda",
        "melhora", "avanca", "ajuda", "fim", "executa", "estado", "guarda", "recupera"
    };

    istringstream iss_args(argumentos);
    string comando_nome;
    string texto_a_mais;

    iss_args >> ws; //elimina espacos em branco no inico

    if ( !iss_args.eof() && !(iss_args >> comando_nome) ) {
        escreveOutput(false,"[FALHOU] Comando indicado nao existe na lista de comandos");
        return obtemOutput();
    }

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,msg_falha_demasiados_args);
        return obtemOutput();
    }


    //////////////////////////////////////////

    ostringstream output;

    if (comando_nome.empty()) {
        //comando só "ajuda"
        output << "LISTA DE COMANDOS DO SIMULADOR DE FABRICA" << endl;
        for (string& nome_cmd : lista_comandos) {
            Comando* cmd = InterfaceComandos::criaComando(nome_cmd);
            output << "\t" << cmd->ajuda(false) << endl;
            delete cmd;
        }
        escreveOutput(false, output.str());
        return obtemOutput();
    }

    //"ajuda" + <espacos em branco> + comando pretendido
    for (const string& nome_cmd : lista_comandos) {
        if (comando_nome == nome_cmd) {
            Comando* cmd = InterfaceComandos::criaComando(comando_nome);
            output << cmd->ajuda(true) << endl;
            delete cmd;
            escreveOutput(false, output.str());
            return obtemOutput();
        }
    }
    escreveOutput(false,"[FALHOU] Comando indicado nao existe na lista de comandos");
    return obtemOutput();

}

string CmdAjuda::ajuda(bool ajuda_completa) const {

    string ajuda_base = "ajuda [comando]";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'ajuda' - Lista comandos e explicacao de parametros" << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t[comando] - se especificado, ajuda completa especifica ao comando. Se omitido, lista todos os comandos."<<endl;
    output << "\texemplo: " << endl;
    output << "\t\tajuda compra"<<endl;

    return output.str();
}
