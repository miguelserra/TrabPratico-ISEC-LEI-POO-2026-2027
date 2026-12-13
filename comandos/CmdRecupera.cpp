//
// Created by miguel on 13/12/2026.
//

#include "CmdRecupera.h"

Comando::OutputComando CmdRecupera::executa( SimuladorFabrica& simulador_ref, const string& argumentos ) {

    Fabrica* pfab = simulador_ref.obtemPtrFabrica();

    if ( !verificaFabricaCriada( pfab ) ) { return obtemOutput(); }

    istringstream iss_args( argumentos );
    string nome_salvaguarda;
    if ( !(iss_args >> nome_salvaguarda) ) {
        escreveOutput( false, "[FALHOU] Erro ao tentar ler o nome da introduzido" );
        return obtemOutput();
    }

    //Deteta se tem demasiados argumentos
    if ( !verificaTextoAMais( iss_args ) ) { return obtemOutput(); }

    if (!simulador_ref.recuperaFabrica(nome_salvaguarda)) {
        escreveOutput(false, "[FALHOU] A salvaguarda indicada nao existe");
        return obtemOutput();
    }

    escreveOutput(true, "[SUCESSO] Fabrica recuperada: " + nome_salvaguarda);
    return obtemOutput();
}


string CmdRecupera::ajuda( bool ajuda_completa ) const {

    string ajuda_base = "recupera <nome>";

    if ( !ajuda_completa ) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'recupera' - Recupera a copia da fabrica indicada, mas engenheiros ficam livres." << endl;
    output << "\tutilizacao:" << endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nome> - nome da salvaguarda a recuperar" << endl;
    output << "\texemplo: " << endl;
    output << "\t\trecupera antes" << endl;

    return output.str();
}
