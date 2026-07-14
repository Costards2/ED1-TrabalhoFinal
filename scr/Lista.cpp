#include "../includes/Lista.hpp"
#include <iostream>

using namespace std;

/**
 * Construtor do Nodo.nó.
 */
Nodo::Nodo(Conteudo c) {
    dado = c;
    proximo = nullptr;
}

/**
 * Construtor da Lista.
 */
Lista::Lista() {
    cabeca = nullptr;
}

/**
 * Destrutor da Lista.
 */
Lista::~Lista() {
    Nodo* atual = cabeca;
    while (atual != nullptr) {
        // Guarda a referência do próximo antes de destruir o nó atual
        Nodo* proximoNo = atual->proximo;
        delete atual;
        atual = proximoNo;
    }
}

/**
 * Insere um novo conteúdo mantendo a ordenação alfabética crescente (A-Z).
 */
void Lista::inserirConteudo(Conteudo c) {
    Nodo* novoNodo = new Nodo(c);
    
    // A lista está vazia OU o novo elemento deve se tornar a nova cabeça (ordem alfabética)
    if (cabeca == nullptr || cabeca->dado.getNome() >= c.getNome()) {
        novoNodo->proximo = cabeca; // O novo nó aponta para a antiga cabeça
        cabeca = novoNodo;         // A cabeça do catálogo passa a ser o novo nó
        return;
    }
    
    // O elemento pertence ao meio ou ao fim da lista.
    // Percorre a estrutura procurando o ponto exato onde o próximo elemento é lexicograficamente maior.
    Nodo* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() < c.getNome()) {
        atual = atual->proximo;
    }
    
    // Insere o novo nó entre o nó 'atual' e o nó 'atual->proximo'
    novoNodo->proximo = atual->proximo;
    atual->proximo = novoNodo;
}

/**
 * Remove um conteúdo do catálogo buscando pelo nome exato.
 * Reajusta os ponteiros vizinhos para manter a integridade da corrente da lista e libera a memória.
 */
bool Lista::removerConteudo(string nome) {
    // Validação inicial (Guard Clause): Se a lista estiver vazia, não há o que remover
    if (cabeca == nullptr) return false;
    
    // Cso no qual o elemento que bate com o nome procurado é a própria cabeça da lista
    if (cabeca->dado.getNome() == nome) {
        Nodo* aux = cabeca;       // Guarda o endereço antigo para poder deletar depois
        cabeca = cabeca->proximo; // Desloca o início da lista para o segundo elemento
        delete aux;               // Libera a memória do nó removido
        return true;
    }
    
    //Varre a lista procurando o elemento, mantendo o ponteiro no nó ANTERIOR (atual)
    Nodo* atual = cabeca;
    while (atual->proximo != nullptr && atual->proximo->dado.getNome() != nome) {
        atual = atual->proximo;
    }
    
    // Se o loop parou porque encontrou o elemento (ou seja, 'atual->proximo' não é nulo)
    if (atual->proximo != nullptr) {
        Nodo* aux = atual->proximo;    // Alvo da remoção
        atual->proximo = aux->proximo; // O anterior pula o alvo e aponta direto para o seguinte
        delete aux;                    // Libera a memória do alvo
        return true;
    }
    
    return false; // Retorna falso se o título digitado não foi localizado na lista
}

/**
 * Exibe na tela todos os elementos presentes na lista.
 * Utiliza um ponteiro iterador local para não perder a referência do início da lista.
 */
void Lista::listar() const {
    if (cabeca == nullptr) {
        cout << "Lista vazio." << endl;
        return;
    }
    
    // Ponteiro auxiliar caminha pela lista do início ao fim
    Nodo* Proxy = cabeca;
    while (Proxy != nullptr) {
        cout << "Nome: " << Proxy->dado.getNome() << endl
             << " | Tipo: " << Proxy->dado.getTipoString() << endl
             << " | Genero: " << Proxy->dado.getGeneroString()<< endl
             << " | Ano: " << Proxy->dado.getAnoLancamento() << endl
             << " | Views: " << Proxy->dado.getNumVisualizacoes() << endl<< endl;
        
        // Move o iterador para o próximo nó da corrente
        Proxy = Proxy->proximo;
    }
}

/**
 * Getter publico da cabeça
 */
Nodo* Lista::getCabeca() const {
    return cabeca;
}