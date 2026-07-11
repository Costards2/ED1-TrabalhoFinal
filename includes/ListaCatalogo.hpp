#ifndef LISTACATALOGO_HPP
#define LISTACATALOGO_HPP

#include "Conteudo.hpp"

// Elemento individual da lista simplesmente encadeada ordenada
class Nodo {
public:
    Conteudo dado;
    Nodo* proximo;

    // Construtor inline fixando o ponteiro proximo como nulo por seguranca
    Nodo(Conteudo c);
};

class ListaCatalogo {
private:
    Nodo* cabeca; // Ponteiro para o inicio da nossa lista de catalogo

public:
    ListaCatalogo();
    ~ListaCatalogo(); // Destrutor obrigatorio para limpar os nodos da memoria

    void inserirConteudo(Conteudo c);
    bool removerConteudo(std::string nome);
    void listarCatalogo() const;
    Nodo* getCabeca() const; // Getter necessario para o Pedro e a Miris integrarem as classes
};

#endif // LISTACATALOGO_HPP