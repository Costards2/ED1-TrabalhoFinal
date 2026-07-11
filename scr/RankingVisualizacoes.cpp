#include "RankingVisualizacoes.hpp"
#include <iostream>

using namespace std;

NodoDuplo::NodoDuplo(Conteudo c) {
    dado = c;
    anterior = nullptr;
    proximo = nullptr;
}

RankingVisualizacoes::RankingVisualizacoes() {
    cabeca = nullptr;
    tamanho = 0;
}

// Como a lista e circular, o laco usa o tamanho exato para nao cair em loop eterno
RankingVisualizacoes::~RankingVisualizacoes() {
    if (cabeca == nullptr) return;

    NodoDuplo* atual = cabeca;
    for (int i = 0; i < tamanho; i++) {
        NodoDuplo* prox = atual->proximo;
        delete atual;
        atual = prox;
    }
    cabeca = nullptr;
}

// Corta o elemento com menos views para manter o tamanho sob controle
void RankingVisualizacoes::removerUltimo() {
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

// Incrementa views, atualiza se ja existir ou reinsere ordenado decrescente
void RankingVisualizacoes::registrarVisualizacao(Conteudo c) {
    c.incrementarVisualizacao();

    // Passo 1: Varre a lista circular para ver se o titulo ja esta la dentro
    if (cabeca != nullptr) {
        NodoDuplo* atual = cabeca;
        for (int i = 0; i < tamanho; i++) {
            if (atual->dado.getNome() == c.getNome()) {
                atual->dado = c; // Atualiza o objeto interno com o novo numero de views
                
                // Se nao for a cabeca e houver mais itens, desconecta temporariamente para reordenar
                if (tamanho > 1 && atual != cabeca) {
                    atual->anterior->proximo = atual->proximo;
                    atual->proximo->anterior = atual->anterior;
                    tamanho--;
                    break;
                }
                
                // Trata a subida dinamica caso a nova contagem mude quem e o Top #1
                while (cabeca != cabeca->proximo && cabeca->proximo->dado.getNumVisualizacoes() > cabeca->dado.getNumVisualizacoes()) {
                    cabeca = cabeca->proximo;
                }
                return;
            }
            atual = atual->proximo;
        }
    }

    NodoDuplo* novoNodo = new NodoDuplo(c);

    // Passo 2: Se for o primeiro item, cria a estrutura circular basica
    if (cabeca == nullptr) {
        cabeca = novoNodo;
        cabeca->proximo = cabeca;
        cabeca->anterior = cabeca;
        tamanho++;
        return;
    }

    // Passo 3: Insercao ordenada decrescente por numero de visualizacoes
    if (novoNodo->dado.getNumVisualizacoes() >= cabeca->dado.getNumVisualizacoes()) {
        NodoDuplo* ultimo = cabeca->anterior;
        novoNodo->proximo = cabeca;
        novoNodo->anterior = ultimo;
        cabeca->anterior = novoNodo;
        ultimo->proximo = novoNodo;
        cabeca = novoNodo; // Novo Top #1 do ranking
        tamanho++;
    } else {
        NodoDuplo* atual = cabeca;
        while (atual->proximo != cabeca && atual->proximo->dado.getNumVisualizacoes() > novoNodo->dado.getNumVisualizacoes()) {
            atual = atual->proximo;
        }
        novoNodo->proximo = atual->proximo;
        novoNodo->anterior = atual;
        atual->proximo->anterior = novoNodo;
        atual->proximo = novoNodo;
        tamanho++;
    }

    // Mantem a lista limitada de acordo com a diretiva #define la de cima
    if (tamanho > LIMITE_RANKING) {
        removerUltimo();
    }
}

// Lógica visual do carrossel interativo. Move o ponteiro de acordo com a tecla capturada
void RankingVisualizacoes::imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const {
    if (cabeca == nullptr) {
        cout << "Ranking vazio." << endl;
        return;
    }

    // Se o carrossel acabou de abrir, comeca pelo Top #1
    if (noAtual == nullptr) {
        noAtual = cabeca;
    } else {
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->proximo;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->anterior;
        }
    }

    // Varre para descobrir numericamente a posicao real do nodo dentro do ranking
    int posicao = 1;
    NodoDuplo* buscaPosicao = cabeca;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->proximo;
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

NodoDuplo* RankingVisualizacoes::getCabeca() const {
    return cabeca;
}