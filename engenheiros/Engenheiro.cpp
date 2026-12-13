//
// Created by miguel on 30/11/2026.
//

#include "Engenheiro.h"

#include <sstream>
#include "../maquinas/Maquina.h"

int Engenheiro::proximo_id = 0;


Engenheiro::Engenheiro( string nome ) : nome( nome ), id( ++proximo_id ), pmaquina_atribuida( nullptr ) {}


Engenheiro::Engenheiro( const Engenheiro& outro ) : nome( outro.nome ), id( outro.id ), pmaquina_atribuida( nullptr ) {}


string Engenheiro::obtemNome() const            { return nome; }
int Engenheiro::obtemId() const                 { return id; }
int Engenheiro::obtemCustoContratacao() const   { return custo_contratacao; }
int Engenheiro::obtemCustoSalarial()            { return salario; }
int Engenheiro::obtemGanhoProdutividade() const { return reducao_duracao; }

void Engenheiro::atribuiMaquina( Maquina* pmaq )    { pmaquina_atribuida = pmaq; }
Maquina* Engenheiro::obtemMaquinaAtribuida() const  { return pmaquina_atribuida; }

string Engenheiro::obtemInfo() const {
    ostringstream output;

    output << "ID: " << id << " - Nome: " << nome << " - Atribuicao: ";

    if ( pmaquina_atribuida == nullptr ) {
        output << "Livre";
    }
    else {
        output << pmaquina_atribuida->obtemDesignacao() << " em " << pmaquina_atribuida->obtemPosicaoABC();
    }

    return output.str();
}
