//
// Created by miguel on 18/10/2026.
//

#include "Fabrica.h"

#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../auxiliares/Random.h"
#include "../auxiliares/Tradutor.h"


Fabrica::Fabrica( int numero_linhas, int numero_colunas )
    : num_linhas( numero_linhas ), num_colunas( numero_colunas ), instante( 0 ), num_maquinas( 0 ), num_engenheiros( 0 ) {
    if ( numero_linhas < 1 || numero_linhas > Settings::fabrica_max_linhas ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Número de linhas fora do intervalo de valores válidos" );
    }
    if ( numero_colunas < 1 || numero_colunas > Settings::fabrica_max_colunas ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Número de colunas fora do intervalo de valores válidos" );
    }

    if ( numero_linhas * numero_colunas < num_min_posicoes ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Número de posições geradas inferior à quantidade de depositos + crateras" );
    };

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    vector<vector<char>> mapa = vector( num_linhas, vector( num_colunas, ' ' ) );

    int l, c;
    for ( const auto& terreno : terrenos_tipo2numero ) {
        for ( int i = 0; i < terreno.second; ++i ) {
            while ( true ) {
                l = Random::getRandom( num_linhas - 1 );
                c = Random::getRandom( num_colunas - 1 );
                if ( mapa[l][c] == ' ' ) {
                    mapa[l][c] = terreno.first; //simbolo
                    break;
                }
            }
        }
    }

    //CRIA AS POSIÇOES E DEVOLVE ERRO EM CASO DE FALHA -> ainda tem memory leak? questionar prof *****
    if ( !criaPosicoesFabrica( mapa ) ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Falha ao criar a fabrica" );
    };
}


Fabrica::Fabrica( const string& nome_ficheiro_txt )
    : num_linhas( 0 ), num_colunas( 0 ), instante( 0 ), num_maquinas( 0 ), num_engenheiros( 0 ) {
    ifstream fs;

    int numero_linhas_declaradas;
    int numero_colunas_declaradas;

    fs.open( nome_ficheiro_txt );

    if ( !fs.good() ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Erro ao tentar abrir o ficheiro do mapa de fabrica" );
    }

    fs >> numero_linhas_declaradas;
    if ( !fs || numero_linhas_declaradas < 1 || numero_linhas_declaradas > Settings::fabrica_max_linhas )
        throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o numero de linhas declaradas e' invalido" );

    fs >> numero_colunas_declaradas;
    if ( !fs || numero_colunas_declaradas < 1 || numero_colunas_declaradas > Settings::fabrica_max_colunas )
        throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o numero de colunas declaradas e' invalido" );


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    num_linhas = numero_linhas_declaradas;
    num_colunas = numero_colunas_declaradas;


    vector<vector<char>> mapa = vector( num_linhas, vector( num_colunas, ' ' ) );

    string linha_de_texto;
    for ( int l = 0; l < numero_linhas_declaradas; ++l ) {
        fs >> linha_de_texto;

        if ( !fs ) {
            throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica - o mapa de fabrica tem menos linhas que as declaradas" );
        }

        if ( (int)linha_de_texto.length() != numero_colunas_declaradas ) {
            throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: numero de colunas lidas diferente das declaradas" );
        }

        char simbolo_lido = 0;
        for ( int c = 0; c < numero_colunas_declaradas; ++c ) {
            simbolo_lido = linha_de_texto.at( c );
            if ( simbolo_lido != '.' && terrenos_tipo2numero.find( simbolo_lido ) == terrenos_tipo2numero.end() ) {
                throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: carater invalido no mapa" );
            }
            mapa[l][c] = linha_de_texto.at( c );
        }
    }

    fs >> linha_de_texto;
    if ( fs ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Erro ao ler o ficheiro da fabrica: mapa de fabrica tem mais linhas que as declaradas" );
    }

    fs.close();


    //CRIA AS POSIÇOES E DEVOLVE ERRO EM CASO DE FALHA -> ainda tem memory leak? questionar prof *****
    if ( !criaPosicoesFabrica( mapa ) ) {
        throw invalid_argument( "Construtor da classe Fabrica --> Falha ao criar a fabrica" );
    };
}

Fabrica::Fabrica( const Fabrica& outro )
    : posicoes( outro.posicoes ), num_linhas( outro.num_linhas ), num_colunas( outro.num_colunas )
      , instante( outro.instante ), num_maquinas( outro.num_maquinas ), num_engenheiros( outro.num_engenheiros )
      , outputs_ultimo_instante( outro.outputs_ultimo_instante ), map_qtds_itens_export( outro.map_qtds_itens_export )
      , saldo_creditos( outro.saldo_creditos ) {

    for ( auto& [id, peng] : outro.map_ptr_engenheiros ) {
        map_ptr_engenheiros.insert({id, new Engenheiro(*peng)});
    }

    for ( auto& linha : posicoes ) {
        for ( auto& pos : linha ) {
            if ( pos.obtemPtrMaquina() != nullptr ) {
                set_ptr_posicoes_com_maquina.insert( &pos );
            }
        }
    }
}


Fabrica::~Fabrica() {
    for ( auto& [id, peng] : map_ptr_engenheiros ) {
        delete peng;
    }
}


bool Fabrica::criaPosicoesFabrica( const vector<vector<char>>& mapa ) {
    posicoes = vector<vector<PosicaoFabrica>>( num_linhas, vector<PosicaoFabrica>( num_colunas ) );

    for ( int l = 0; l < num_linhas; ++l ) {
        for ( int c = 0; c < num_colunas; ++c ) {
            Terreno* pterr = Terreno::criaTerrenoPorSimbolo( mapa[l][c] );
            if ( !posicoes[l][c].atribuiTerreno( pterr ) ) {
                return false;
            };
        }
    }
    return true;
}

string Fabrica::avancaInstante() {
    ostringstream output;

    ++instante;

    for ( PosicaoFabrica* ppos : set_ptr_posicoes_com_maquina ) {
        Maquina* pmaquina = ppos->obtemPtrMaquina();
        Terreno* pterr = ppos->obtemPtrTerreno();

        if ( pmaquina == nullptr ) {
            throw invalid_argument( "[FALHOU] Set de posicoes com maquina devolveu ponteiro nulo para maquina" );
        }

        output << pmaquina->opera( *this );
        auto [l, c] = pmaquina->obtemCoordPosFabrica();
        string coordABC = Tradutor::traduzCood2ABC( l, c );

        if ( pterr != nullptr ) {
            string designacao_terr = pterr->obtemDesignacao();
            Terreno* novo_terreno = pterr->transformar();
            if ( novo_terreno == nullptr ) {
                continue;
            }
            //deposito esgotado != nullptr
            ppos->atribuiTerreno( novo_terreno );
            output << designacao_terr << " esgotado em " << coordABC << endl;
        }
    }

    saldo_creditos -= Engenheiro::obtemCustoSalarial() * (int)map_ptr_engenheiros.size();

    if ( saldo_creditos <= 0 ) {
        engenheirosAbandonamFabrica();
    }

    outputs_ultimo_instante = output.str();
    return outputs_ultimo_instante;
}


string Fabrica::obtemMapaTerrenos() const {
    ostringstream output;
    for ( int l = 0; l < num_linhas; ++l ) {
        for ( int c = 0; c < num_colunas; ++c ) {
            Maquina* pmaq = posicoes[l][c].obtemPtrMaquina();
            if ( pmaq != nullptr ) {
                output << pmaq->obtemSimbolo();
                continue;
            }
            Terreno* pterr = posicoes[l][c].obtemPtrTerreno();
            output << (pterr == nullptr ? '?' : pterr->obtemSimbolo());
        }
        output << endl;
    }
    return output.str();
}


string Fabrica::obtemInfoCompletaPosicao( int linha, int coluna ) const {
    Terreno* pterreno = posicoes[linha][coluna].obtemPtrTerreno();
    Maquina* pmaquina = posicoes[linha][coluna].obtemPtrMaquina();

    if ( pterreno == nullptr ) {
        return "N/A";
    }

    string info_terreno = posicoes[linha][coluna].obtemPtrTerreno()->obtemInfo();

    if ( pmaquina == nullptr ) {
        return info_terreno;
    }

    string info_maquina = posicoes[linha][coluna].obtemPtrMaquina()->obtemInfo();
    return info_terreno + info_maquina;
}


string Fabrica::resumoUltimoInstante() const {
    return outputs_ultimo_instante;
}


int Fabrica::compraMaquina( Maquina* pmaquina ) {
    auto [linha, coluna] = pmaquina->obtemCoordPosFabrica();

    PosicaoFabrica& ppos = posicoes[linha][coluna];

    if ( saldo_creditos < pmaquina->obtemCustoCompra() ) { return 1; } //falta saldo
    if ( ppos.obtemPtrMaquina() != nullptr ) { return 2; } //maquina ja existe
    if ( !ppos.obtemPtrTerreno()->aceitaMaquinas() ) { return 3; } //terreno invalido
    if ( !ppos.atribuiMaquina( pmaquina ) ) { return 4; } //erro na atribuiçao de maquina

    saldo_creditos -= pmaquina->obtemCustoCompra();
    set_ptr_posicoes_com_maquina.insert( &ppos );
    num_maquinas++;
    return 0;
}

bool Fabrica::contrataEngenheiro( Engenheiro* peng ) {
    if ( saldo_creditos < peng->obtemCustoContratacao() ) { return false; } //falta saldo

    saldo_creditos -= peng->obtemCustoContratacao();
    int id_eng = peng->obtemId();
    map_ptr_engenheiros.insert( {id_eng, peng} );
    num_engenheiros++;
    return true;
}

int Fabrica::atribuiEngenheiro( int id_engenheiro, int linha, int coluna ) {
    auto it = map_ptr_engenheiros.find( id_engenheiro );

    if ( it == map_ptr_engenheiros.end() ) { return 1; } //engenheiro não existe

    Engenheiro* peng = it->second;
    Maquina* pmaq_atual = peng->obtemMaquinaAtribuida();
    Maquina* pmaq_nova = posicoes[linha][coluna].obtemPtrMaquina();

    if ( pmaq_nova == nullptr ) { return 2; } //psosicao sem maquina

    if ( pmaq_atual != nullptr ) { pmaq_atual->remove1Engenheiro(); }
    pmaq_nova->adiciona1Engenheiro();
    peng->atribuiMaquina( pmaq_nova );

    return 0;
}

pair<int, int> Fabrica::substituiPorIA( int id_do_desgracado ) {
    //engenheiro vai de ferias permanentes

    auto it = map_ptr_engenheiros.find( id_do_desgracado );

    if ( it == map_ptr_engenheiros.end() ) { return {-2, -2}; } //engenheiro não existe

    Engenheiro* peng = it->second;
    Maquina* pmaq = it->second->obtemMaquinaAtribuida();

    map_ptr_engenheiros.erase( it );
    delete peng;
    num_engenheiros--;

    if ( pmaq != nullptr ) {
        pmaq->remove1Engenheiro();
        return pmaq->obtemCoordPosFabrica();
    }

    return {-1, -1}; //engenheiro sem maquina
}

bool Fabrica::vendeMaquina( int linha, int coluna ) {
    PosicaoFabrica& pos_ref = posicoes[linha][coluna];
    Maquina* pmaq = pos_ref.obtemPtrMaquina();
    if ( pmaq == nullptr ) { return false; }

    int custo_de_compra = pmaq->obtemCustoCompra();
    if ( custo_de_compra < 0 ) {
        return false;
    }

    //remove associacao de engs
    for ( auto& [id, peng] : map_ptr_engenheiros ) {
        if ( pmaq == peng->obtemMaquinaAtribuida() ) {
            peng->atribuiMaquina( nullptr );
        }
    }

    pos_ref.removeMaquina();
    set_ptr_posicoes_com_maquina.erase( &pos_ref );
    saldo_creditos += (custo_de_compra * maquina_percentagem_venda) / 100; //manter como inteiro...
    num_maquinas--;
    return true;
}


bool Fabrica::rodaMaquina( char direcao, int linha, int coluna ) {
    Maquina* pmaquina = posicoes[linha][coluna].obtemPtrMaquina();
    if ( pmaquina == nullptr ) { return false; } //podia ver se é lancador mas e' indiferente

    pmaquina->defineDirecao( direcao );
    return true;
}

void Fabrica::adicionaCreditos( int quantia ) {
    saldo_creditos += quantia;
}


PosicaoFabrica& Fabrica::obtemPosicao( int linha, int coluna ) {
    return posicoes[linha][coluna];
}

int Fabrica::obtemNumLinhas() const { return num_linhas; }
int Fabrica::obtemNumColunas() const { return num_colunas; }
int Fabrica::obtemNumCreditos() const { return saldo_creditos; }
int Fabrica::obtemInstante() const { return instante; }
int Fabrica::obtemNumMaquinas() const { return num_maquinas; }
int Fabrica::obtemNumEngenheiros() const { return num_engenheiros; }


void Fabrica::engenheirosAbandonamFabrica() {
    for ( auto it = map_ptr_engenheiros.begin(); it != map_ptr_engenheiros.end(); ) {
        //nao adicionar incremento ao iterador aqui!!!!
        Engenheiro* peng = it->second;
        Maquina* pmaq = peng->obtemMaquinaAtribuida();
        if ( pmaq != nullptr ) {
            pmaq->remove1Engenheiro();
        }
        it = map_ptr_engenheiros.erase( it ); //devolve iterador para proximo elemento
        delete peng;
    }
    num_engenheiros = 0; //reset ao numero de engenehiros na fabrica
}

void Fabrica::contabilizaItemExportado( char simbolo ) {
    map_qtds_itens_export.at( simbolo )++;
}

int Fabrica::obtemNumItensExportados() const {
    int total = 0;
    for ( auto [simbolo, quantidade] : map_qtds_itens_export ) {
        total += quantidade;
    }
    return total;
}

string Fabrica::obtemInfoCompleta() const {
    ostringstream output;

    output << endl;
    output << "+=============><==============+" << endl;
    output << "|====> ESTADO DA FABRICA <====|" << endl;
    output << "+=============><==============+" << endl;
    output << endl;
    output << "Instante: " << instante << " /  Creditos: " << saldo_creditos << endl;
    output << endl;


    // MAQUINAS //////////////////////////////////////////////////
    output << endl << string( 31, '-' ) << endl;
    output << "MAQUINAS [total = " << num_maquinas << "]" << endl;

    for ( auto* ppos : set_ptr_posicoes_com_maquina ) {
        const Maquina* pmaq = ppos->obtemPtrMaquina();

        if ( pmaq == nullptr ) { continue; }

        output << "> Pos " << pmaq->obtemPosicaoABC() << " -> " << pmaq->obtemDesignacao() << " -> Saida: ";
        output << Tradutor::traduzCharDirecao( pmaq->obtemDirecao() ) << endl;

        output << "  | Itens: " << pmaq->listaItems() << endl;
        output << "  | Engenheiros: ";

        for ( const auto& [id, peng] : map_ptr_engenheiros ) {
            if ( peng->obtemMaquinaAtribuida() == pmaq ) {
                output << id << " ";
            }
        }

        if ( pmaq->obtemNumEngenheiros() == 0 ) {
            output << "N/A";
        }

        output << endl;
    }

    // ENGENHEIROS ///////////////////////////////////////////////

    output << endl << string( 31, '-' ) << endl;
    output << "ENGENHEIROS [total = " << num_engenheiros << "]" << endl;

    for ( const auto& [id, peng] : map_ptr_engenheiros ) {
        output << "> " << peng->obtemInfo() << endl;
    }

    // ITENS EXPORTADOS //////////////////////////////////////////

    output << endl << string( 31, '-' );
    output << endl << "EXPORTACOES" << endl;

    for ( auto& [simbolo, quantidade] : map_qtds_itens_export ) {
        output << Tradutor::traduzSimboloItem( simbolo )
            << ": " << quantidade << endl;
    }

    return output.str();
}
