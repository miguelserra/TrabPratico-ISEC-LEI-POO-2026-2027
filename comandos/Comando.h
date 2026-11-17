//
// Created by miguel on 15/11/2026.
//

#ifndef PROJCLION_COMANDO_H
#define PROJCLION_COMANDO_H
#include <string>
#include "../Simulador.h"

using namespace std;

class Comando {
public:
    class OutputComando {
    public:
        OutputComando() : sucessoCmd(false){}
        void escreve(bool sucesso, const string msg) {
            sucessoCmd = sucesso;
            mensagemCmd = msg;
        };
        bool teveSucesso() const {return sucessoCmd;}
        string obterMsg() { return mensagemCmd; }
    private:
        bool sucessoCmd;
        string mensagemCmd;
    };

    void escreveOutput(bool sucesso, string msg_erro);
    OutputComando obtemOutput();

    virtual OutputComando executa(Simulador& simulador, const string& argumentos) = 0;
    virtual string ajuda() const = 0;
    virtual ~Comando() = default;


private:
    Simulador* psimulador;
    string argumentos;
    OutputComando resultado;
};


#endif //PROJCLION_COMANDO_H
