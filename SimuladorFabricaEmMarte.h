//
// Created by miguel on 18/10/2026.
//

#ifndef PROJCLION_PROGRAMAFABRICAEMMARTE_H
#define PROJCLION_PROGRAMAFABRICAEMMARTE_H

#include "Ecra.h"
#include "Fabrica.h"

class SimuladorFabricaEmMarte {

public:
    SimuladorFabricaEmMarte();
    void obtemInputGestor(string input_utilizador);


    

private:
    Ecra ecra;
    Fabrica fabrica;
};


#endif //PROJCLION_PROGRAMAFABRICAEMMARTE_H
