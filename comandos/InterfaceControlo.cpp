//
// Created by miguel on 15/11/2026.
//

#include "InterfaceControlo.h"

#include <stdexcept>

#include "CmdAjuda.h"
#include "CmdAvanca.h"
#include "CmdCarrega.h"
#include "CmdCompra.h"
#include "CmdEstado.h"
#include "CmdFabrica.h"
#include "CmdFim.h"
#include "CmdLPosicao.h"
#include "CmdRoda.h"
#include "CmdVende.h"

Comando* InterfaceControlo::obtemComando(string comando_nome) {

    Comando* pcomando = nullptr;

    if( comando_nome == "fabrica")          pcomando = new CmdFabrica();
    /*else if( comando_nome == "carrega")     pcomando = new CmdCarrega(psimulador, comando_args);
    else if( comando_nome == "lposicao")    pcomando = new CmdLPosicao(psimulador, comando_args);
    else if( comando_nome == "compra")      pcomando = new CmdCompra(psimulador, comando_args);
    else if( comando_nome == "vende")       pcomando = new CmdVende(psimulador, comando_args);
    else if( comando_nome == "roda")        pcomando = new CmdRoda(psimulador, comando_args);
    else if( comando_nome == "avanca")      pcomando = new CmdAvanca(psimulador, comando_args);
    else if( comando_nome == "estado")      pcomando = new CmdEstado(psimulador, comando_args);
    else if( comando_nome == "ajuda")       pcomando = new CmdAjuda(psimulador, comando_args);
    else if( comando_nome == "fim")         pcomando = new CmdFim(psimulador, comando_args);
    */


    return pcomando;
}