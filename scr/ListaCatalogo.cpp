#include "ListaCatalogo.hpp"
#include <iostream>

using namespace std;

Node::Node(Conteudo c) {
    dado = c;
    proximo = nullptr;
}

ListaCatalogo::ListaCatalogo() {
    cabeca = nullptr;
}

void ListaCatalogo::inserirConteudo(Conteudo c) {
    Node* novoNo = new Node(c);
    
    if (cabeca == nullptr || cabeca->dado.getNome() >= c.getNome()) {
        novoNo->proximo = cabeca;
        cabeca = novoNo;
        return;
    }
    
    Node* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() < c.getNome()) {
        atual = atual->proximo;
    }
    
    novoNo->proximo = atual->proximo;
    atual->proximo = novoNo;
}

bool ListaCatalogo::removerConteudo(string nome) {
    if (cabeca == nullptr) return false;
    
    if (cabeca->dado.getNome() == nome) {
        Node* aux = cabeca;
        cabeca = cabeca->proximo;
        delete aux;
        return true;
    }
    
    Node* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() != nome) {
        atual = atual->proximo;
    }
    
    if (atual->proximo != nullptr) {
        Node* aux = atual->proximo;
        atual->proximo = aux->proximo;
        delete aux;
        return true;
    }
    
    return false;
}

void ListaCatalogo::listarCatalogo() const {
    if (cabeca == nullptr) {
        cout << "Catalogo vazio." << endl;
        return;
    }
    
    Node* Proxy = cabeca;
    while (Proxy != nullptr) {
        cout << "Nome: " << Proxy->dado.getNome() 
             << " | Tipo: " << Proxy->dado.getTipoString()
             << " | Genero: " << Proxy->dado.getGeneroString()
             << " | Ano: " << Proxy->dado.getAnoLancamento()
             << " | Views: " << Proxy->dado.getNumVisualizacoes() << endl;
        Proxy = Proxy->proximo;
    }
}

Node* ListaCatalogo::getCabeca() const {
    return cabeca;
}