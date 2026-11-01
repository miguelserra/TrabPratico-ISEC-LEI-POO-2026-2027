//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_PROGRAMAFABRICAEMMARTE_H
#define PROJCLION_PROGRAMAFABRICAEMMARTE_H

#include "Ecra.h"
#include "Fabrica.h"
#include "RepresentaFabrica.h"

class SimuladorFabricaEmMarte {

public:
    SimuladorFabricaEmMarte();
    bool criaFabrica(int numero_linhas, int numero_colunas);
    bool carregaFabrica(string nome_ficheiro_txt_DUMMY);
    string lposicao (string posicao, int n = 0) const;
    ~SimuladorFabricaEmMarte();

private:
    void subrotinaAuxCriacaoFabrica(Fabrica &fabrica);

private:
    Fabrica* fabrica_ptr;
    RepresentaFabrica* representa_fabrica_ptr;
};


#endif //PROJCLION_PROGRAMAFABRICAEMMARTE_H
