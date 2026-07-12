#ifndef ARVORE_HPP
#define ARVORE_HPP

#include <string>
#include <fstream>
#include "ListaCatalogo.hpp"

class nodo {
public:
    std::string tipo;
    std::string texto; 
    nodo *nao;
    nodo *sim;
};

class Arvore {
public:
    nodo* raiz;

    Arvore();
    ListaCatalogo percorrer(nodo* raiz);
    nodo* criar(std::ifstream& arq);
};

#endif // ARVORE_HPP