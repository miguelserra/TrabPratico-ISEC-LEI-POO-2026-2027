//
// Created by miguel on 30/11/2026.
//

#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>
#include "../Settings.h"

class Maquina;

using namespace std;

class Engenheiro {
public:
    Engenheiro(string nome);
    Engenheiro(const Engenheiro& outro);

    static int proximo_id;

    int obtemId() const;
    string obtemNome() const;
    int obtemCustoContratacao() const;

    static int obtemCustoSalarial();
    int obtemGanhoProdutividade() const;
    string obtemInfo() const;

    void atribuiMaquina(Maquina* pmaq);
    Maquina* obtemMaquinaAtribuida() const;

private:
    string nome;
    int id;
    Maquina* pmaquina_atribuida;

    static const int custo_contratacao = Settings::engenheiro_custo_contratacao;
    static const int salario = Settings::engenheiro_salario;
    static const int reducao_duracao = Settings::engenheiro_reducao_duracao;
};


#endif //ENGENHEIRO_H
