#ifndef LISTADUPLA_HPP
#define LISTADUPLA_HPP

#include "Conteudo.hpp"

class nodo2 {
public:
    Conteudo dado;
    nodo2* ant;
    nodo2* prox;

};

class ListaDupla{
    public:
    nodo2 *inicio;
    nodo2* atual;

    ListaDupla();
    void inserir(Conteudo c);
    void remover();
    Conteudo moverAtual(char op);
    void visualizar();
    void assistir();
};

#endif // NODODUPLO_HPP