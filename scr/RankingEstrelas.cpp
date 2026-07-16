#include "../includes/RankingEstrelas.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

RankingEstrelas::RankingEstrelas() : ListaDupla() {}

void RankingEstrelas::inserir(Conteudo c) {
    // 1º PASSO: Verifica se o filme já existe. Se sim, removemos o antigo para reinserir ordenado
    if (inicio != nullptr) {
        nodo2* aux = inicio;
        for (int i = 0; i < tamanho; i++) {
            if (aux->dado.getNome() == c.getNome()) {
                // Se for o único nó da lista
                if (tamanho == 1) {
                    inicio->dado = c;
                    atual = inicio;
                    return;
                }

                // Se for a cabeça da lista (com mais nós nela)
                if (aux == inicio) {
                    inicio = inicio->prox;
                }

                // Desconecta o nó antigo
                aux->ant->prox = aux->prox;
                aux->prox->ant = aux->ant;
                
                delete aux; // Deleta para evitar vazamento de memória
                tamanho--;
                break; // Agora o break sai do loop para que o 2º passo o insira ordenadamente
            }
            aux = aux->prox;
        }
    }

    // 2º PASSO: Cria o nó (seja novo ou readequando a posição de um atualizado)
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
    bool eMaiorOuIgual = (novoNodo->dado.getMediaEstrelas() > inicio->dado.getMediaEstrelas()) || 
                         (novoNodo->dado.getMediaEstrelas() == inicio->dado.getMediaEstrelas() && 
                          novoNodo->dado.getTotalAvaliacoes() >= inicio->dado.getTotalAvaliacoes());

    if (eMaiorOuIgual) {
        nodo2* ultimo = inicio->ant;
        novoNodo->prox = inicio;
        novoNodo->ant = ultimo;
        inicio->ant = novoNodo;
        ultimo->prox = novoNodo;
        inicio = novoNodo; 
    } else {
        nodo2* aux = inicio;
        while (aux->prox != inicio) {
            bool proximoEMelhor = (aux->prox->dado.getMediaEstrelas() > novoNodo->dado.getMediaEstrelas()) ||
                                  (aux->prox->dado.getMediaEstrelas() == novoNodo->dado.getMediaEstrelas() && 
                                   aux->prox->dado.getTotalAvaliacoes() > novoNodo->dado.getTotalAvaliacoes());
            if (!proximoEMelhor) break;
            aux = aux->prox;
        }
        novoNodo->prox = aux->prox;
        novoNodo->ant = aux;
        aux->prox->ant = novoNodo;
        aux->prox = novoNodo;
    }
    tamanho++;

    if (tamanho > LIMITE_RANKING_NOTAS) {
        removerUltimo(); 
    }
    atual = inicio; 
}

void RankingEstrelas::imprimirCarrossel(nodo2*& noAtual, char direcao) const {
    if (inicio == nullptr) {
        cout << "Ranking de avaliacoes vazio." << endl;
        return;
    }

    if (noAtual == nullptr) {
        noAtual = inicio;
    } else {
        if (direcao == '>' || direcao == '>') {
            noAtual = noAtual->prox;
        } else if (direcao == '<' || direcao == '<') {
            noAtual = noAtual->ant;
        }
    }

    int posicao = 1;
    nodo2* buscaPosicao = inicio;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->prox;
    }

    cout << "=== CRITICA E SUCESSO (TOP " << LIMITE_RANKING_NOTAS << " MELHORES NOTAS) ===" << endl;
    cout << "Posicao dos Criticos: #" << posicao << endl;
    cout << "Nome: " << noAtual->dado.getNome() << endl;
    cout << "Tipo: " << noAtual->dado.getTipoString() << endl;
    cout << "Genero: " << noAtual->dado.getGeneroString() << endl;
    cout << "Avaliacao: " << fixed << setprecision(1) << noAtual->dado.getMediaEstrelas() 
         << " / 5.0 (" << noAtual->dado.getTotalAvaliacoes() << " votos)" << endl;
    cout << "Views do Publico: " << noAtual->dado.getNumVisualizacoes() << endl;
    cout << "========================================" << endl;
    cout << "[<] Voltar | [>] Avancar | [M] Menu Principal" << endl;
}