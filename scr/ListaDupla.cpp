#include "../includes/ListaDupla.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

// Construtor padrão limpa os ponteiros
ListaDupla::ListaDupla() {
    inicio = nullptr;
    atual = nullptr;
    tamanho = 0;
}

// Destrutor padrão: limpa toda a memória heap da lista circular
ListaDupla::~ListaDupla() {
    if (inicio == nullptr) return;

    nodo2* noAtual = inicio;
    for (int i = 0; i < tamanho; i++) {
        nodo2* proximoNo = noAtual->prox;
        delete noAtual;
        noAtual = proximoNo;
    }
    inicio = nullptr;
    atual = nullptr;
}

// Remove o último nó (útil para podar os rankings)
void ListaDupla::removerUltimo() {
    if (inicio == nullptr) return;

    nodo2* ultimo = inicio->ant;
    if (inicio == ultimo) {
        delete inicio;
        inicio = nullptr;
    } else {
        nodo2* penultimo = ultimo->ant;
        penultimo->prox = inicio;
        inicio->ant = penultimo;
        delete ultimo;
    }
    tamanho--;
}

// Inserção padrão (insere sempre no final da lista circular)
void ListaDupla::inserir(Conteudo c) {
    nodo2* novo = new nodo2;
    if (novo == nullptr) {
        exit(1);
    }
    novo->dado = c;

    if (inicio == nullptr) {
        inicio = novo;
        novo->ant = inicio;
        novo->prox = inicio;
    } else {
        nodo2* ultimo = inicio->ant;
        novo->prox = inicio;
        novo->ant = ultimo;
        ultimo->prox = novo;
        inicio->ant = novo;
    }
    atual = inicio;
    tamanho++;
}

// Remove o nó apontado por 'atual'
void ListaDupla::remover() {
    if (atual == nullptr) {
        cout << "Sem itens na lista, insira primeiro." << endl;
        return;
    }
    nodo2* aux = atual;
    
    if (atual->prox == atual) {
        inicio = nullptr;
        atual = nullptr;
    } else {
        atual->ant->prox = atual->prox;
        atual->prox->ant = atual->ant;
        if (atual == inicio) {
            inicio = atual->prox;
        }
        atual = atual->prox;
    }
    delete aux;
    tamanho--;
}

// Navegação do carrossel
Conteudo ListaDupla::moverAtual(char op) {
    if (atual != nullptr) {
        if (op == '<') atual = atual->ant;
        if (op == '>') atual = atual->prox;
        return atual->dado;
    }
    return Conteudo();
}

// Renderiza a interface do carrossel de navegação
void ListaDupla::visualizar() {
    if (inicio == nullptr) {
        cout << "Nenhum conteudo disponivel nesta lista." << endl;
        system("pause");
        return;
    }
    char op;
    do {
        system("cls");
        menu(atual);
        cin >> op;
        if (isupper(op)) op = tolower(op);

        switch (op) {
            case '>':
            case '<':
                moverAtual(op);
                break;
            case 'x':
                return;
            case 'a':
                assistir();
                return;
        }
    } while (true);
}

// Função auxiliar de renderização atualizada para mostrar as estrelas e votos
void menu(nodo2* atual) {
    cout << "Nome: " << atual->dado.getNome() << endl
         << " | Tipo: " << atual->dado.getTipoString() << endl
         << " | Genero: " << atual->dado.getGeneroString() << endl
         << " | Ano: " << atual->dado.getAnoLancamento() << endl
         << " | Views: " << atual->dado.getNumVisualizacoes() << endl
         << " | Avaliacao: " << fixed << setprecision(1) << atual->dado.getMediaEstrelas() 
         << " / 5.0 (" << atual->dado.getTotalAvaliacoes() << " votos)" << endl << endl; 

    cout << "< - Ant \t> - Prox \ta - assistir\tx: sair" << endl;
    cout << "Digite sua opcao: ";
}

// Simula a reprodução de um conteúdo
void ListaDupla::assistir() {
    char op;
    atual->dado.incrementarVisualizacao();

    do {
        system("cls");
        cout << "Voce assistiu: " << atual->dado.getNome() << endl;
        cout << "Deseja avaliar?(S ou N): ";
        cin >> op;
        if (islower(op)) op = toupper(op);
        
        switch (op) {
            case 'S':
                atual->dado.avaliarConteudo();
                return;
            case 'N':
                return;
            default:
                cout << "Escolha uma opcao valida!" << endl;
                system("pause");
        }
    } while (true);
}

nodo2* ListaDupla::getInicio() const { return inicio; }
nodo2* ListaDupla::getAtual() const { return atual; }
int ListaDupla::getTamanho() const { return tamanho; }