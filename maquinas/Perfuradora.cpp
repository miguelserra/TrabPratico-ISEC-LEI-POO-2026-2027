//
// Created by miguel on 22/11/2026.
//

#include "Perfuradora.h"
#include "../Fabrica.h"
#include "../auxiliares/Tradutor.h"

Perfuradora::Perfuradora(int linha, int coluna, char direcao)
    : Maquina(linha, coluna, direcao, simbolo, custo, custo_melhoria, prob_perda, periodo, capacidade, itens_validos) {}


string Perfuradora::opera(Fabrica &fabrica_ref) {

    ostringstream output;
    output << Maquina::opera(fabrica_ref);

    //PROCESSO DE EXTRAÇAO ---------------------------------------------------------------------------------------------
    //verifica se esta em condiçoes de extrair materia prima
    if (!estaProntaParaProduzirItem()) { return output.str(); } //metodo reduz o tempo em 1 unidade

    auto [pos_linha, pos_coluna] = obtemCoordPosFabrica();
    string coordABC = Tradutor::traduzCood2ABC(pos_linha,pos_coluna);

    Terreno* pterr = fabrica_ref.obtemPosicao(pos_linha,pos_coluna).obtemPtrTerreno();

    if (pterr == nullptr) {
        output << "Perfuradora na posicao " << coordABC << ": [ERRO] nenhum terreno definido na posicao da fabrica" << endl;
        return output.str();
    }

    //procura extrair item
    Item* pitem = pterr->extracaoMatPrima();
    if ( pitem == nullptr ) { return output.str(); }

    //procura guardar item na lista
    if ( !recebePtrItem(pitem) ) {
        delete pitem;
        //deposito foi decrementado na extracao --> é valido?? validou-se que tem capacidade de receber, em cima...
        output << "Perfuradora na posicao " << coordABC << ": [ERRO] problema a guardar item de materia prima" << endl;
        return output.str();
    }

    //tudo com sucesso
    output << "Perfuradora na posicao " << coordABC << ": extraiu " << pitem->obtemDesignacao() <<endl;
    return output.str();
}

