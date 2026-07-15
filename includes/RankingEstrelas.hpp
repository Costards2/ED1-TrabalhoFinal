#ifndef RANKINGESTRELAS_HPP
#define RANKINGESTRELAS_HPP

#include "ListaDupla.hpp" 

const int LIMITE_RANKING_NOTAS = 5;

// RankingEstrelas herda publicamente os atributos e métodos de ListaDupla
class RankingEstrelas : public ListaDupla {
private:
    // A classe pai (ListaDupla) já tem: nodo2* inicio, nodo2* atual, int tamanho

public:
    RankingEstrelas();
    
    // Sobrescreve o método de inserção com a palavra-chave override
    void inserir(Conteudo c) override;
    
    void imprimirCarrossel(nodo2*& noAtual, char direcao) const;
};

#endif // RANKINGESTRELAS_HPP