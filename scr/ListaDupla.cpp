#include "../includes/ListaDupla.hpp"
#include <iostream>

using namespace std;

// Construtor inicializando os ponteiros vizinhos como nulos
ListaDupla::ListaDupla() {
    inicio = nullptr;
}

void ListaDupla :: inserir(Conteudo c){
    nodo2 *novo,*aux;
    novo = new nodo2;

    if(novo == nullptr){
        exit(1);
    }

    novo->dado = c;

    if(inicio == nullptr){
        inicio = novo;
        novo->ant = inicio;
        novo->prox = inicio;
        
    }
    else{
        aux = inicio;
        if(aux->prox == inicio){
            novo->prox = aux->prox;
            novo->ant = aux;
            aux->prox = novo;
            inicio->ant = novo;

            aux = novo;
        }
        else{
            novo->prox = aux->prox;
            aux->prox->ant = novo;
            novo->ant = aux;
            aux->prox = novo; 
        }
        
    }
    atual = aux;
}

void ListaDupla::remover(){
    nodo2 *aux;
   
    aux = atual;
    if(atual == nullptr){
        cout << "Sem palavras na frase, insira primeiro";
        return;
    }
    atual->ant->prox = atual->prox;
    atual->prox->ant = atual->ant;
    delete aux;
}

Conteudo ListaDupla::moverAtual(char op){
    if(op == '<'){
        atual = atual->ant;
    }
    if(op == '>'){
        atual = atual->prox;
    }

    return atual->dado;
}

void ListaDupla::visualizar(){
    char op;

    do{
        system("cls");
        menu(atual);
        cin >> op;
        if(isupper(op))
            op = tolower(op);

        switch(op){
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
        

    }while(1);
}

void menu(nodo2 *atual){
    cout << "Nome: " << atual->dado.getNome() << endl
             << " | Tipo: " << atual->dado.getTipoString() << endl
             << " | Genero: " << atual->dado.getGeneroString()<< endl
             << " | Ano: " << atual->dado.getAnoLancamento() << endl
             << " | Views: " << atual->dado.getNumVisualizacoes() << endl<< endl; 

    cout << "< - Ant \t> - Prox \ta- assistir\tx: sair" << endl;
    cout << "Digite sua opcao: ";
}

void ListaDupla::assistir(){
    char op;
    atual->dado.incrementarVisualizacao();

    do{
        system("cls");
        cout << "Você assistiu: " << atual->dado.getNome() << endl;
        cout << "Deseja avaliar?(S ou N): ";
        cin >> op;
        if (islower(op))
                op =toupper(op);
        
        switch (op)
        {
        case 'S':
            atual->dado.avaliarConteudo();
            break;
        case 'N':
            return;
        default:
            cout << "Escolha uma opção válida";
        }
    }while(1);
}