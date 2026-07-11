#ifndef NODODUPLO_HPP
#define NODODUPLO_HPP

#include "Conteudo.hpp"

// Classe utilitaria para listas duplamente encadeadas circulares
class NodoDuplo {
public:
    Conteudo dado;
    NodoDuplo* anterior;
    NodoDuplo* proximo;

    NodoDuplo(Conteudo c);
};

#endif // NODODUPLO_HPP