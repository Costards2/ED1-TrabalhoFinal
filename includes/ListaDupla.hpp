#ifndef LISTADUPLA_HPP
#define LISTADUPLA_HPP

#include "Conteudo.hpp"

// O nó agora é definido uma única vez aqui
class nodo2 {
public:
    Conteudo dado;
    nodo2* ant;
    nodo2* prox;
};

class ListaDupla {
protected:
    // protected permite que as classes filhas (Rankings) acessem esses ponteiros diretamente
    nodo2* inicio;
    nodo2* atual;
    int tamanho;

public:
    ListaDupla();
    virtual ~ListaDupla(); // Destrutor virtual para garantir a limpeza correta na herança

    // Tornamos virtual para que os rankings possam sobrescrever com suas regras de ordenação
    virtual void inserir(Conteudo c);
    void remover();
    void removerUltimo();
    Conteudo moverAtual(char op);
    void visualizar();
    void assistir();

    // Getters necessários para acesso externo seguro
    nodo2* getInicio() const;
    nodo2* getAtual() const;
    int getTamanho() const;
};

void menu(nodo2* atual);

#endif // LISTADUPLA_HPP