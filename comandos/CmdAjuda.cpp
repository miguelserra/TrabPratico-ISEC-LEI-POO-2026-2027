//
// Created by miguel on 15/11/2026.
//

#include "CmdAjuda.h"

#include "InterfaceControlo.h"


Comando::OutputComando CmdAjuda::executa(Fabrica *&pfabrica_ref, const string &argumentos) {

    pfabrica_ref = pfabrica_ref; //Lol
    string comandos[] = {"fabrica","carrega","lposicao","compra","vende","roda","avanca"};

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
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }


    //////////////////////////////////////////

    ostringstream output;

    if (comando_nome.empty()) {
        //comando só "ajuda"
        output << "LISTA DE COMANDOS DO SIMULADOR DE FABRICA" << endl;
        for (string nome_lista : comandos) {
            Comando* cmd = InterfaceControlo::obtemComando(nome_lista);
            output << "\t" << cmd->ajuda(false) << endl;
        }
        escreveOutput(true, output.str());
        return obtemOutput();
    }
    else {
        //"ajuda" + <espacos em branco> + comando pretendido
        for (string nome_lista : comandos) {
            if (comando_nome == nome_lista) {
                Comando* cmd = InterfaceControlo::obtemComando(comando_nome);
                output << cmd->ajuda(true) << endl;
                escreveOutput(true, output.str());
                return obtemOutput();
            }
        }
        escreveOutput(false,"[FALHOU] Comando indicado nao existe na lista de comandos");
        return obtemOutput();
    }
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
