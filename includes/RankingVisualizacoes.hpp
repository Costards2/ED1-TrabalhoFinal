#ifndef RANKINGVISUALIZACOES_HPP
#define RANKINGVISUALIZACOES_HPP

#include "Conteudo.hpp"

// Define a quantidade maxima de itens exibidos no carrossel (Top 5, Top 10...)
#define LIMITE_RANKING 5

// Nodo Duplo adaptado para permitir navegacao de ida e volta (Esquerda/Direita)
class NodoDuplo {
public:
    Conteudo dado;
    NodoDuplo* anterior;
    NodoDuplo* proximo;

    NodoDuplo(Conteudo c);
};

class RankingVisualizacoes {
private:
    NodoDuplo* cabeca;
    int tamanho; // Controle rigoroso do tamanho para respeitar o limite definido

    void removerUltimo(); // Funcao interna executada quando o ranking estoura o limite

public:
    RankingVisualizacoes();
    ~RankingVisualizacoes();

    void registrarVisualizacao(Conteudo c);
    void imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const; // Controla o loop e impressao visual
    NodoDuplo* getCabeca() const;
};

#endif // RANKINGVISUALIZACOES_HPP