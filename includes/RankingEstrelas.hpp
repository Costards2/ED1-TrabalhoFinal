#ifndef RANKINGESTRELAS_HPP
#define RANKINGESTRELAS_HPP

#include "Conteudo.hpp"

// Forward Declaration substituindo o #include "NodoDuplo.hpp"
class NodoDuplo; 

#define LIMITE_RANKING_NOTAS 5

class RankingEstrelas {
private:
    NodoDuplo* cabeca;
    int tamanho;
    void removerUltimo();

public:
    RankingEstrelas();
    ~RankingEstrelas();

    void registrarAvaliacao(Conteudo c);
    void imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const;
    NodoDuplo* getCabeca() const;
};

#endif // RANKINGESTRELAS_HPP