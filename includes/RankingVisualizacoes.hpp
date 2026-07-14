#ifndef RANKINGVISUALIZACOES_HPP
#define RANKINGVISUALIZACOES_HPP

#include "Conteudo.hpp"
#include "NodoDuplo.hpp"

#define LIMITE_RANKING 5

class RankingVisualizacoes {
private:
    ListaDupla* cabeca;
    int tamanho; 

    void removerUltimo(); 

public:
    RankingVisualizacoes();
    ~RankingVisualizacoes();

    void registrarVisualizacao(Conteudo c);
    void imprimirCarrossel(ListaDupla*& noAtual, char direcao) const; 
    ListaDupla* getCabeca() const;
};

#endif // RANKINGVISUALIZACOES_HPP