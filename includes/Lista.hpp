#ifndef LISTA_HPP
#define LISTA_HPP

#include "Conteudo.hpp"

class Nodo {
public:
    Conteudo dado;
    Nodo* proximo;

    Nodo(Conteudo c);
};

class Lista {
private:
    Nodo* cabeca; 

public:
    Lista();
    ~Lista(); 

    void inserirConteudo(Conteudo c);
    bool removerConteudo(std::string nome);
    void listar() const;
    Nodo* getCabeca() const; 
};

#endif // LISTA_HPP