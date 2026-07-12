#ifndef LISTACATALOGO_HPP
#define LISTACATALOGO_HPP

#include "Conteudo.hpp"

class Nodo {
public:
    Conteudo dado;
    Nodo* proximo;

    Nodo(Conteudo c);
};

class ListaCatalogo {
private:
    Nodo* cabeca; 

public:
    ListaCatalogo();
    ~ListaCatalogo(); 

    void inserirConteudo(Conteudo c);
    bool removerConteudo(std::string nome);
    void listarCatalogo() const;
    Nodo* getCabeca() const; 
};

#endif // LISTACATALOGO_HPP