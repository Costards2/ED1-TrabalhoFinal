#ifndef LISTA_DUPLA_HPP
#define LISTA_DUPLA_HPP

#include "NodoDuplo.hpp"

// Enum simples para definir o critério de ordenação do ranking
enum class TipoRanking {
    VISUALIZACOES,
    ESTRELAS
};

class ListaDupla {
private:
    NodoDuplo* cabeca;
    int tamanho;
    int limiteMaximo;
    TipoRanking tipo;

    void removerUltimo();
    bool comparar(const Conteudo& novo, const Conteudo& atual) const;

public:
    // Construtor parametrizado para definir o tipo de ranking e o limite do TOP
    ListaDupla(TipoRanking tipoRanking, int limite);
    ~ListaDupla();

    void registrarConteudo(Conteudo c);
    void imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const;
    
    NodoDuplo* getCabeca() const;
    int getTamanho() const;
};

#endif