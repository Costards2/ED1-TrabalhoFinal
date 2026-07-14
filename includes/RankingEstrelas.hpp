#ifndef RANKINGESTRELAS_HPP
#define RANKINGESTRELAS_HPP

#include "Conteudo.hpp"

class ListaDupla; 

#define LIMITE_RANKING_NOTAS 5

class RankingEstrelas {
private:
    ListaDupla* cabeca;
    int tamanho;
    void removerUltimo();

public:
    RankingEstrelas();
    ~RankingEstrelas();

    void registrarAvaliacao(Conteudo c);
    void imprimirCarrossel(ListaDupla*& noAtual, char direcao) const;
    ListaDupla* getCabeca() const;
};

#endif // RANKINGESTRELAS_HPP