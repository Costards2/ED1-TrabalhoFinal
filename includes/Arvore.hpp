#ifndef ARVORE_HPP
#define ARVORE_HPP

#include "../includes/ListaDupla.hpp"
#include "../includes/Lista.hpp"
#include <iostream>
#include <fstream>
#include <string>


using namespace std;

class nodo{
    public:
    char tipo;
    string texto;
    nodo *nao, *sim;
};

class Arvore{
    private:
    nodo * raiz;
    nodo* criar(ifstream& arq);

    public:
    ListaDupla percorrer(Lista &catalogo);
    Arvore();
};

#endif