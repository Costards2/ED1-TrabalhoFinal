#ifndef ARVORE_HPP
#define ARVORE_HPP

#include <string>
#include <fstream>
#include "ListaDupla.hpp"
#include "Lista.hpp"

// Struct necessária para guardar as preferências extraídas das folhas da árvore
struct Preferencia {
    std::string texto;
    int idTipo;
    int idGenero;
};

// Estrutura do nó da Árvore de Decisão
struct nodo {
    char tipo; // 'P' para Pergunta, 'R' para Resposta (Folha)
    std::string texto;
    nodo* sim;
    nodo* nao;
};

class Arvore {
public:
    nodo* raiz;

    // Métodos auxiliares privados
    nodo* criar(std::ifstream& arq);
    Preferencia converter(nodo* atual);
    void montarPref(Preferencia pref, Lista &catalogo, ListaDupla &l);

public:
    Arvore();
    void percorrer(Lista &catalogo, ListaDupla &l);
};

#endif // ARVORE_HPP
