//
// Created by miguel on 15/11/2026.
//

#ifndef COMANDO_H
#define COMANDO_H
#include <string>
#include "../Fabrica.h"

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

    virtual OutputComando executa(Fabrica* pfab, const string& argumentos) = 0;
    virtual string ajuda() const = 0;
    virtual ~Comando() = default;

private:
    string argumentos;
    OutputComando resultado;
};


#endif //COMANDO_H
