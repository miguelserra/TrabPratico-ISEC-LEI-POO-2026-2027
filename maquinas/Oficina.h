//
// Created by miguel on 22/11/2026.
//

#ifndef OFICINA_H
#define OFICINA_H

#include "Maquina.h"
#include "../Settings.h"

class Oficina : public Maquina{
public:
    Oficina( int linha, int coluna, char direcao );
    Oficina( const Oficina& outro );
    Oficina& operator=( const Oficina& outro );

    Maquina* clone() const override;

    string opera( Fabrica& fabrica_ref ) override;
    string listaItems() const override;
    bool recebePtrItem( Item* pitem ) override;
    bool estaProntaParaTratarItem() override;
    bool aplicaMelhoria() override;
    string obtemInfoMelhoria() const override;

private:
    void produzKitHabitat();

private:
    static const char simbolo = 'O';
    static const int custo = Settings::oficina_custo;
    static const int custo_melhoria = Settings::oficina_melhoria_custo;
    static const int efeito_melhoria = Settings::oficina_melhoria_reducao_duracao;
    static const int max_melhorias = Settings::oficina_melhoria_max;
    static const int prob_perda = 0;
    static const int capacidade = Settings::oficina_receita_kits_produzidos;
    static const int periodo = Settings::oficina_duracao;
    inline static const string itens_que_aceita = "pia";
    inline static const string itens_que_envia = "k";

    int num_plaquinhas_grandes_ferro;
    int num_jerricans_agua;
    int num_pazadas_silicio_puro;
    bool recebeu_melhoria;
    static const int capacidade_ferro = Settings::oficina_receita_placas_ferro;
    static const int capacidade_agua = Settings::oficina_receita_agua;
    static const int capacidade_silicio = Settings::oficina_receita_silicio_puro;
    static const int melhoria_periodo_oficina = Settings::oficina_melhoria_reducao_duracao;
};

#endif //OFICINA_H
