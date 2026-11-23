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

    Comando();
    virtual ~Comando() = default;
    virtual string ajuda(bool ajuda_completa) const = 0;
    virtual OutputComando executa(Fabrica*& pfabrica_ref, const string& argumentos) = 0;

    void escreveOutput(bool sucesso, string msg_erro);
    OutputComando obtemOutput();

protected:
    //metodos aux
    int processaInput(Fabrica*& pfab_ref, const string& posicao);
    int obtemLinhaInput() const;
    int obtemColunaInput() const;

private:
    string argumentos;
    OutputComando resultado;
    string posicao_str;
    int linha;
    int coluna;
};


#endif //COMANDO_H
