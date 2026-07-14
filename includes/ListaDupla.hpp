#ifndef LISTADUPLA_HPP
#define LISTADUPLA_HPP

#include "Conteudo.hpp"

class ListaDupla {
public:
    Conteudo dado;
    ListaDupla* ant;
    ListaDupla* proximo;

    ListaDupla(Conteudo c);
};

#endif // NODODUPLO_HPP