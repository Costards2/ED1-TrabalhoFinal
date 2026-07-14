#ifndef RANKINGVISUALIZACOES_HPP
#define RANKINGVISUALIZACOES_HPP

#include "Conteudo.hpp"
#include "ListaDupla.hpp"

#define LIMITE_RANKING 5

class RankingVisualizacoes {
private:
    nodo2* cabeca;
    int tamanho; 

    void removerUltimo(); 

public:
    RankingVisualizacoes();
    ~RankingVisualizacoes();

    void registrarVisualizacao(Conteudo c);
    void imprimirCarrossel(nodo2* &noAtual, char direcao) const; 
    nodo2* getCabeca() const;
};

#endif // RANKINGVISUALIZACOES_HPP