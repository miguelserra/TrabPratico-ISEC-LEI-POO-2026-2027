//
// Created by miguel on 15/11/2026.
//

#include <sstream>
#include "CmdCompra.h"
#include "CmdFabrica.h"
#include "../maquinas/Silo.h"
#include "../maquinas/Perfuradora.h"
#include "../maquinas/Refinaria.h"
#include "../maquinas/Transportador.h"
#include "../maquinas/Oficina.h"
#include "../maquinas/Lancador.h"

Comando::OutputComando CmdCompra::executa(Fabrica*& pfab_ref, const string &argumentos) {

    if (pfab_ref == nullptr) {
        escreveOutput(false,"[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando");
        return obtemOutput();
    }

    istringstream iss_args(argumentos);
    string tipo;
    string posicao;
    string dir;
    string texto_a_mais;
    int res;

    iss_args >> tipo;
    iss_args >> posicao;
    iss_args >> dir;

    res = processaInput(pfab_ref, posicao);
    if (res !=0) {
        if (res == 1) { escreveOutput(false,"[FALHOU] Posicao de fabrica invalida"); }
        if (res == 2) { escreveOutput(false,"[FALHOU] Posicao escolhida tem uma Cratera"); }
        return obtemOutput();
    }

    //usei string para contemplar input multi caracter
    if (dir != "c" && dir != "b" && dir != "e" && dir != "d") {
        escreveOutput(false,"[FALHOU] Direcao de saida invalida");
        return obtemOutput();
    }

    iss_args >> texto_a_mais;
    if (iss_args) {
        escreveOutput(false,"[FALHOU] Foram passados demasiados argumentos ao comando");
        return obtemOutput();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    Maquina* pmaquina = nullptr;

    //usei string para contemplar input multi caracter
    string nome_da_maquina;
    if (tipo == "s") {
        pmaquina = new Silo(dir[0]);
        nome_da_maquina = "Silo";
    }
    else if (tipo == "p") {
        pmaquina = new Perfuradora(dir[0]);
        nome_da_maquina = "Perforadora";
    }
    else if (tipo == "r") {
        pmaquina = new Refinaria(dir[0]);
        nome_da_maquina = "Refinaria";
    }
    else if (tipo == "o") {
        pmaquina = new Oficina(dir[0]);
        nome_da_maquina = "Oficina";
    }
    else if (tipo == "t") {
        pmaquina = new Transportador(dir[0]);
        nome_da_maquina = "Transportador";
    }
    else if (tipo == "l") {
        pmaquina = new Lancador(dir[0]);
        nome_da_maquina = "Lancador";
    }
    else {
        escreveOutput(false,"[FALHOU] Tipo de maquina desconhecido");
        return obtemOutput();
    }

    res = pfab_ref->compraMaquina(pmaquina, obtemLinhaInput(), obtemColunaInput());
    if (res != 0) {
        if (res == 1) { escreveOutput(false,"[FALHA] Saldo insuficiente para adquirir maquina"); }
        if (res == 2) { escreveOutput(false,"[FALHA] Ja existe uma Maquina na posicao indicada"); }
        delete pmaquina;
        return obtemOutput();
    }

    string mensagem = "[SUCESSO] " + nome_da_maquina + " criado";
    escreveOutput(true,mensagem);
    return obtemOutput();
}

string CmdCompra::ajuda() const {
    return "";
}
