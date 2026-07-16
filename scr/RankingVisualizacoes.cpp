#include "../includes/RankingVisualizacoes.hpp"
#include <iostream>

using namespace std;

RankingVisualizacoes::RankingVisualizacoes() : ListaDupla() {}

void RankingVisualizacoes::inserir(Conteudo c) {
    // 1º PASSO: Procura se o filme já está no ranking para remover e atualizar a posição
    if (inicio != nullptr) {
        nodo2* aux = inicio;
        for (int i = 0; i < tamanho; i++) {
            if (aux->dado.getNome() == c.getNome()) {
                if (tamanho == 1) {
                    inicio->dado = c;
                    atual = inicio;
                    return;
                }

                if (aux == inicio) {
                    inicio = inicio->prox;
                }

                aux->ant->prox = aux->prox;
                aux->prox->ant = aux->ant;
                
                delete aux; // Libera memória do nó antigo desatualizado
                tamanho--;
                break; 
            }
            aux = aux->prox;
        }
    }

    // 2º PASSO: Cria o novo nó ordenadamente
    nodo2* novoNodo = new nodo2();
    novoNodo->dado = c;

    if (inicio == nullptr) {
        inicio = novoNodo;
        inicio->prox = inicio;
        inicio->ant = inicio;
        atual = inicio;
        tamanho++;
        return;
    }

    // Regra de Ordenação
    if (novoNodo->dado.getNumVisualizacoes() >= inicio->dado.getNumVisualizacoes()) {
        nodo2* ultimo = inicio->ant;
        novoNodo->prox = inicio;
        novoNodo->ant = ultimo;
        inicio->ant = novoNodo;
        ultimo->prox = novoNodo;
        inicio = novoNodo; 
    } else {
        nodo2* aux = inicio;
        while (aux->prox != inicio && aux->prox->dado.getNumVisualizacoes() > novoNodo->dado.getNumVisualizacoes()) {
            aux = aux->prox;
        }
        novoNodo->prox = aux->prox;
        novoNodo->ant = aux;
        aux->prox->ant = novoNodo;
        aux->prox = novoNodo;
    }
    tamanho++;

    if (tamanho > LIMITE_RANKING) {
        removerUltimo(); 
    }
    atual = inicio; 
}

void RankingVisualizacoes::imprimirCarrossel(nodo2*& noAtual, char direcao) const {
    if (inicio == nullptr) {
        cout << "Ranking vazio." << endl;
        return;
    }

    if (noAtual == nullptr) {
        noAtual = inicio;
    } else {
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->prox;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->ant;
        }
    }

    int posicao = 1;
    nodo2* buscaPosicao = inicio;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->prox;
    }

    cout << "=== CARROSSEL DE DESTAQUES (TOP " << LIMITE_RANKING << ") ===" << endl;
    cout << "Posicao no Ranking: #" << posicao << endl;
    cout << "Nome: " << noAtual->dado.getNome() << endl;
    cout << "Tipo: " << noAtual->dado.getTipoString() << endl;
    cout << "Genero: " << noAtual->dado.getGeneroString() << endl;
    cout << "Views: " << noAtual->dado.getNumVisualizacoes() << endl;
    cout << "========================================" << endl;
    cout << "[E] Voltar | [D] Avancar | [M] Menu Principal" << endl;
}