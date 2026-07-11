#include "../includes/ListaCatalogo.hpp"
#include <iostream>

using namespace std;

// Construtor do Nodo repassando o objeto Conteudo por copia
Nodo::Nodo(Conteudo c) {
    dado = c;
    proximo = nullptr;
}

ListaCatalogo::ListaCatalogo() {
    cabeca = nullptr;
}

// Destrutor varrendo a lista e liberando a memoria nodo por nodo para evitar Memory Leak
ListaCatalogo::~ListaCatalogo() {
    Nodo* atual = cabeca;
    while (atual != nullptr) {
        Nodo* proximoNo = atual->proximo;
        delete atual;
        atual = proximoNo;
    }
}

// Insere novos conteudos mantendo a ordem alfabetica (A-Z) de forma automatica
void ListaCatalogo::inserirConteudo(Conteudo c) {
    Nodo* novoNodo = new Nodo(c);
    
    // Caso 1: Lista vazia ou o novo elemento vem antes do primeiro atual
    if (cabeca == nullptr || cabeca->dado.getNome() >= c.getNome()) {
        novoNodo->proximo = cabeca;
        cabeca = novoNodo;
        return;
    }
    
    // Caso 2: Varre a lista ate achar a posicao alfabetica correta
    Nodo* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() < c.getNome()) {
        atual = atual->proximo;
    }
    
    novoNodo->proximo = atual->proximo;
    atual->proximo = novoNodo;
}

// Remove o conteudo pelo nome exato e ajusta os ponteiros envolvidos
bool ListaCatalogo::removerConteudo(string nome) {
    if (cabeca == nullptr) return false;
    
    // Caso especial: O elemento a ser removido esta logo na cabeca
    if (cabeca->dado.getNome() == nome) {
        Nodo* aux = cabeca;
        cabeca = cabeca->proximo;
        delete aux;
        return true;
    }
    
    // Procura o elemento mantendo o rastro do nodo anterior
    Nodo* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() != nome) {
        atual = atual->proximo;
    }
    
    // Se achou, isola o nodo da corrente e deleta
    if (atual->proximo != nullptr) {
        Nodo* aux = atual->proximo;
        atual->proximo = aux->proximo;
        delete aux;
        return true;
    }
    
    return false; // Retorna falso se nao encontrar o titulo no catalogo
}

void ListaCatalogo::listarCatalogo() const {
    if (cabeca == nullptr) {
        cout << "Catalogo vazio." << endl;
        return;
    }
    
    // Ponteiro auxiliar caminhando pela lista sem destruir a referencia da cabeca
    Nodo* Proxy = cabeca;
    while (Proxy != nullptr) {
        cout << "Nome: " << Proxy->dado.getNome() 
             << " | Tipo: " << Proxy->dado.getTipoString()
             << " | Genero: " << Proxy->dado.getGeneroString()
             << " | Ano: " << Proxy->dado.getAnoLancamento()
             << " | Views: " << Proxy->dado.getNumVisualizacoes() << endl;
        Proxy = Proxy->proximo;
    }
}

Nodo* ListaCatalogo::getCabeca() const {
    return cabeca;
}