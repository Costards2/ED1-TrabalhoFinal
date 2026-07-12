#ifndef NODODUPLO_HPP
#define NODODUPLO_HPP

#include "Conteudo.hpp"

class NodoDuplo {
public:
    Conteudo dado;
    NodoDuplo* anterior;
    NodoDuplo* proximo;

    NodoDuplo(Conteudo c);
};

#endif // NODODUPLO_HPP