#ifndef RANKINGVISUALIZACOES_HPP
#define RANKINGVISUALIZACOES_HPP

#include "Conteudo.hpp"
#include "NodoDuplo.hpp"

#define LIMITE_RANKING 5

class RankingVisualizacoes {
private:
    NodoDuplo* cabeca;
    int tamanho; 

    void removerUltimo(); 

public:
    RankingVisualizacoes();
    ~RankingVisualizacoes();

    void registrarVisualizacao(Conteudo c);
    void imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const; 
    NodoDuplo* getCabeca() const;
};

#endif // RANKINGVISUALIZACOES_HPP