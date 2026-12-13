//
// Created by miguel on 15/11/2026.
//

#ifndef COMANDO_H
#define COMANDO_H
#include <string>
#include "../simulador/SimuladorFabrica.h"

using namespace std;

class Comando {

public:
    Comando() = default;
    Comando(const Comando& outro) = default;
    Comando& operator=(const Comando& outro) = default;
    virtual ~Comando() = default;

    //----------------------------------------------------------------------------------------------------------------
    class OutputComando {
    public:
        OutputComando() : deve_imprimir_fabrica(false), deve_terminar_programa(false){}

        void escreve(bool imprime, const string msg, bool terminarProg) {
            deve_imprimir_fabrica = imprime;
            mensagem_output = msg;
            deve_terminar_programa = terminarProg;
        }
        bool deveImprimirFabrica() const        { return deve_imprimir_fabrica; }
        bool obtemFlagTerminarPrograma() const  { return deve_terminar_programa; }
        string obterMsg() const                 { return mensagem_output; }

    private:
        bool deve_imprimir_fabrica;
        string mensagem_output;
        bool deve_terminar_programa;
    };
    //----------------------------------------------------------------------------------------------------------------

    virtual string ajuda(bool ajuda_completa) const = 0;
    virtual OutputComando executa(SimuladorFabrica& pfabrica_ref, const string& argumentos) = 0;

    void escreveOutput(bool deve_imprimir_fab, string msg_output, bool terminar_programa = false);
    OutputComando obtemOutput();

protected:
    //metodos aux
    bool verificaFabricaCriada(Fabrica* pfab);
    bool verificaTextoAMais(istringstream& iss_args);
    bool processaInputPosicao(Fabrica*& pfab_ref, istringstream &iss_args, pair<int, int> &coordenadas_output_byref);

    inline const static string msg_falha_fabrica_null = "[FALHOU] Crie ou Carregue um fabrica antes de invocar este comando";
    inline const static string msg_falha_fabrica_notnull = "[FALHOU] Já existe uma fabrica associada ao simulador";
    inline const static string msg_falha_pos_fabrica_invalida = "[FALHOU] Posicao de fabrica invalida";
    inline const static string msg_falha_demasiados_args = "[FALHOU] Foram passados demasiados argumentos ao comando";
    inline const static string msg_sucesso_fabrica_criada = "[SUCESSO] Fabrica criada!";

private:
    string argumentos;
    OutputComando resultado;
};


#endif //COMANDO_H
