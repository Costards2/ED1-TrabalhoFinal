#ifndef LISTACATALOGO_HPP
#define LISTACATALOGO_HPP

#include "Conteudo.hpp"

class Node {
public:
    Conteudo dado;
    Node* proximo;

    Node(Conteudo c);
};

class ListaCatalogo {
private:
    Node* cabeca;

public:
    ListaCatalogo();

    void inserirConteudo(Conteudo c);
    bool removerConteudo(std::string nome);
    void listarCatalogo() const;
    Node* getCabeca() const;
};

#endif // LISTACATALOGO_HPP