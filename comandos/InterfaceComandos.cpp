//
// Created by miguel on 15/11/2026.
//

#include "InterfaceComandos.h"
#include "CmdAjuda.h"
#include "CmdAtribui.h"
#include "CmdAvanca.h"
#include "CmdCarrega.h"
#include "CmdCompra.h"
#include "CmdContrata.h"
#include "CmdDespede.h"
#include "CmdEstado.h"
#include "CmdExecuta.h"
#include "CmdFabrica.h"
#include "CmdFim.h"
#include "CmdLPosicao.h"
#include "CmdRoda.h"
#include "CmdVende.h"
#include "CmdMelhora.h"
#include "CmdGrava.h"
#include "CmdRecupera.h"

Comando* InterfaceComandos::criaComando( string comando_nome ) {

    Comando* pcomando = nullptr;

    if(      comando_nome == "fabrica" )  { pcomando = new CmdFabrica;   }
    else if( comando_nome == "carrega" )  { pcomando = new CmdCarrega;   }
    else if( comando_nome == "lposicao" ) { pcomando = new CmdLPosicao;  }
    else if( comando_nome == "compra" )   { pcomando = new CmdCompra;    }
    else if( comando_nome == "contrata" ) { pcomando = new CmdContrata;  }
    else if( comando_nome == "despede" )  { pcomando = new CmdDespede;   }
    else if( comando_nome == "atribui" )  { pcomando = new CmdAtribui;   }
    else if( comando_nome == "vende" )    { pcomando = new CmdVende;     }
    else if( comando_nome == "roda" )     { pcomando = new CmdRoda;      }
    else if( comando_nome == "melhora" )  { pcomando = new CmdMelhora;   }
    else if( comando_nome == "avanca" )   { pcomando = new CmdAvanca;    }
    else if( comando_nome == "ajuda" )    { pcomando = new CmdAjuda;     }
    else if( comando_nome == "fim" )      { pcomando = new CmdFim;       }
    else if( comando_nome == "executa" )  { pcomando = new CmdExecuta;   }
    else if( comando_nome == "estado" )   { pcomando = new CmdEstado;    }
    else if( comando_nome == "grava" )    { pcomando = new CmdGrava;     }
    else if( comando_nome == "recupera" ) { pcomando = new CmdRecupera;  }
    else{ return nullptr; }

    return pcomando;
}

Comando::OutputComando InterfaceComandos::processaComando( SimuladorFabrica& simulador_ref, const string& texto ) {
    istringstream iss( texto );
    string comando_nome;
    string comando_args;

    iss >> comando_nome;
    getline( iss, comando_args );

    Comando* comando = criaComando( comando_nome );

    if ( comando == nullptr ) {
        Comando::OutputComando output_comando;
        output_comando.escreve( false, "[FALHOU] Comando desconhecido", false );
        return output_comando;
    }

    Comando::OutputComando resposta = comando->executa( simulador_ref, comando_args );
    delete comando;

    return resposta;
}



