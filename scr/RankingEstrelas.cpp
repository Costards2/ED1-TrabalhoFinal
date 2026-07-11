#include "../includes/RankingEstrelas.hpp"
#include "../includes/NodoDuplo.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

RankingEstrelas::RankingEstrelas() {
    cabeca = nullptr;
    tamanho = 0;
}

// Laco usa o tamanho exato para limpar a memoria da lista circular
RankingEstrelas::~RankingEstrelas() {
    if (cabeca == nullptr) return;

    NodoDuplo* atual = cabeca;
    for (int i = 0; i < tamanho; i++) {
        NodoDuplo* prox = atual->proximo;
        delete atual;
        atual = prox;
    }
    cabeca = nullptr;
}

// Remove o elemento com menor nota (o ultimo do ranking)
void RankingEstrelas::removerUltimo() {
    if (cabeca == nullptr) return;

    NodoDuplo* ultimo = cabeca->anterior;
    if (cabeca == ultimo) {
        delete cabeca;
        cabeca = nullptr;
    } else {
        NodoDuplo* penultimo = ultimo->anterior;
        penultimo->proximo = cabeca;
        cabeca->anterior = penultimo;
        delete ultimo;
    }
    tamanho--;
}

// Registra ou atualiza a posicao do conteudo baseado na media de estrelas
void RankingEstrelas::registrarAvaliacao(Conteudo c) {
    if (cabeca != nullptr) {
        NodoDuplo* atual = cabeca;
        for (int i = 0; i < tamanho; i++) {
            if (atual->dado.getNome() == c.getNome()) {
                atual->dado = c; // Atualiza o objeto com as novas notas
                
                if (tamanho > 1 && atual != cabeca) {
                    atual->anterior->proximo = atual->proximo;
                    atual->proximo->anterior = atual->anterior;
                    tamanho--;
                    break;
                }
                
                while (cabeca != cabeca->proximo && cabeca->proximo->dado.getMediaEstrelas() > cabeca->dado.getMediaEstrelas()) {
                    cabeca = cabeca->proximo;
                }
                return;
            }
            atual = atual->proximo;
        }
    }

    NodoDuplo* novoNodo = new NodoDuplo(c);

    if (cabeca == nullptr) {
        cabeca = novoNodo;
        cabeca->proximo = cabeca;
        cabeca->anterior = cabeca;
        tamanho++;
        return;
    }

    // Ordenacao por media de estrelas (Desempate por total de avaliacoes)
    bool eMaiorOuIgual = (novoNodo->dado.getMediaEstrelas() > cabeca->dado.getMediaEstrelas()) || 
                         (novoNodo->dado.getMediaEstrelas() == cabeca->dado.getMediaEstrelas() && 
                          novoNodo->dado.getTotalAvaliacoes() >= cabeca->dado.getTotalAvaliacoes());

    if (eMaiorOuIgual) {
        NodoDuplo* ultimo = cabeca->anterior;
        novoNodo->proximo = cabeca;
        novoNodo->anterior = ultimo;
        cabeca->anterior = novoNodo;
        ultimo->proximo = novoNodo;
        cabeca = novoNodo;
        tamanho++;
    } else {
        NodoDuplo* atual = cabeca;
        while (atual->proximo != cabeca) {
            bool proximoEMelhor = (atual->proximo->dado.getMediaEstrelas() > novoNodo->dado.getMediaEstrelas()) ||
                                  (atual->proximo->dado.getMediaEstrelas() == novoNodo->dado.getMediaEstrelas() && 
                                   atual->proximo->dado.getTotalAvaliacoes() > novoNodo->dado.getTotalAvaliacoes());
            if (!proximoEMelhor) break;
            atual = atual->proximo;
        }
        novoNodo->proximo = atual->proximo;
        novoNodo->anterior = atual;
        atual->proximo->anterior = novoNodo;
        atual->proximo = novoNodo;
        tamanho++;
    }

    if (tamanho > LIMITE_RANKING_NOTAS) {
        removerUltimo();
    }
}

// Imprime a interface em formato carrossel 
void RankingEstrelas::imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const {
    if (cabeca == nullptr) {
        cout << "Ranking de avaliacoes vazio." << endl;
        return;
    }

    if (noAtual == nullptr) {
        noAtual = cabeca;
    } else {
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->proximo;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->anterior;
        }
    }

    int posicao = 1;
    NodoDuplo* buscaPosicao = cabeca;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->proximo;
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
    cout << "[E] Voltar | [D] Avancar | [M] Menu Principal" << endl;
}

NodoDuplo* RankingEstrelas::getCabeca() const {
    return cabeca;
}