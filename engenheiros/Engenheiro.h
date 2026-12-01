//
// Created by miguel on 30/11/2026.
//

#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>
#include "../Settings.h"
#include "../maquinas/Maquina.h"

using namespace std;

class Engenheiro {
public:
    Engenheiro(string nome);

    static int proximo_id;

    int obtemId() const;
    bool atribuiMaquina(Maquina* pmaquina = nullptr);
    Maquina* obtemPtrMaquinaAssociada() const;
    string obtemInfo() const;

private:
    string nome;
    int id;
    Maquina* pmaquina_associada;
    static const int custo_contratacao = Settings::engenheiro_custo_contratacao;
    static const int salario = Settings::engenheiro_salario;
    static const int reducao_duracao = Settings::engenheiro_reducao_duracao;
};


#endif //ENGENHEIRO_H
