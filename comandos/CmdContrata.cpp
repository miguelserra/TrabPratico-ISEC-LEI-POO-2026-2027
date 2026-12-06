//
// Created by miguel on 15/11/2026.
//

#include <sstream>
#include "CmdContrata.h"
#include "CmdFabrica.h"


Comando::OutputComando CmdContrata::executa(SimuladorFabrica& simulador_ref, const string &argumentos) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if (!verificaFabricaCriada(pfab)) { return obtemOutput(); }

    istringstream iss_args(argumentos);
    string nome_eng;

    iss_args >> ws; //elimina espacos em branco no inico
    iss_args >> nome_eng;
    if (!iss_args) {
        escreveOutput(false,"[FALHOU] <nome> deve ser uma string");
        return obtemOutput();
    }

    if (!verificaTextoAMais(iss_args)) { return obtemOutput(); }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    string mensagem;
    Engenheiro* peng = new Engenheiro(nome_eng);

    bool sucesso = pfab->contrataEngenheiro(peng);
    if (!sucesso) {
        mensagem = "[FALHOU] Saldo insuficiente para contratar um engenheiro (ja pensou em adquirir antes uma subscricao de IA?)";
        escreveOutput(false, mensagem);
        delete peng;
        return obtemOutput();
    }

    mensagem = "[SUCESSO] Engenheiro " + nome_eng + " com ID " + to_string(peng->obtemId())
            + " contratado com sucesso! Mas ja pensou que podia poupar adquirindo antes uma subscricao de IA?";

    escreveOutput(true,mensagem);
    return obtemOutput();
}

string CmdContrata::ajuda(bool ajuda_completa) const {
    string ajuda_base = "contrata <nome>";

    if (!ajuda_completa) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'contrata' - Contrata um novo engenheiro com o nome indicado." << endl;
    output << "\tutilizacao:" <<endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nome> - nome do engenheiro (1 nome apenas sem espacos, nao tem que ser unico)" << endl;
    output << "\texemplo: " << endl;
    output << "\t\tcontrata joaquim"<<endl;

    return output.str();
}