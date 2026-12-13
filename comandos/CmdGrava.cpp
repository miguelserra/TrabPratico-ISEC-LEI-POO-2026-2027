//
// Created by miguel on 13/12/2026.
//

#include "CmdGrava.h"

Comando::OutputComando CmdGrava::executa( SimuladorFabrica& simulador_ref, const string& argumentos ) {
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

    string aviso;
    if ( simulador_ref.gravaFabrica( nome_salvaguarda ) ) {
        aviso = " (gravou por cima de salvaguarda ja existente)";
    }

    escreveOutput( false, "[SUCESSO] Fabrica gravada como " + nome_salvaguarda + aviso);
    return obtemOutput();
}


string CmdGrava::ajuda( bool ajuda_completa ) const {
    string ajuda_base = "grava <nome>";

    if ( !ajuda_completa ) { return ajuda_base; }

    ostringstream output;
    output << endl << "Ajuda - Comando 'grava' - Salvaguarda em memoria uma copia da fabrica e de tudo o que nela se encontrar." << endl;
    output << "\tutilizacao:" << endl;
    output << "\t\t" << ajuda_base << endl;
    output << "\tparametros: " << endl;
    output << "\t\t<nome> - nome da salvaguarda (elimina copia anterior se outra existir com nome igual)" << endl;
    output << "\texemplo: " << endl;
    output << "\t\tgrava antes" << endl;

    return output.str();
}
