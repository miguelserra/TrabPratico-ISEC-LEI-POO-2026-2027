//
// Created by miguel on 15/11/2026.
//

#include "Comando.h"

#include <sstream>

void Comando::escreveOutput(bool sucesso, string msg_erro) {
    resultado.escreve(sucesso, msg_erro);
}

Comando::OutputComando Comando::obtemOutput() {
    return resultado;
}
