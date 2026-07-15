#ifndef RANKINGVISUALIZACOES_HPP
#define RANKINGVISUALIZACOES_HPP

#include "ListaDupla.hpp" 

const int LIMITE_RANKING = 10;

class RankingVisualizacoes : public ListaDupla {
public:
    RankingVisualizacoes();

    // Sobrescreve o método de inserção com a palavra-chave override
    void inserir(Conteudo c) override;
    
    void imprimirCarrossel(nodo2*& noAtual, char direcao) const;
};

#endif // RANKINGVISUALIZACOES_HPP