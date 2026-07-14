#include "../includes/ListaDupla.hpp"
#include <iostream>

using namespace std;

ListaDupla::ListaDupla(TipoRanking tipoRanking, int limite) {
    cabeca = nullptr;
    tamanho = 0;
    tipo = tipoRanking;
    limiteMaximo = limite;
}

ListaDupla::~ListaDupla() {
    if (cabeca == nullptr) return;

    NodoDuplo* atual = cabeca;
    for (int i = 0; i < tamanho; i++) {
        NodoDuplo* prox = atual->proximo;
        delete atual;
        atual = prox;
    }
    cabeca = nullptr;
}

void ListaDupla::removerUltimo() {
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

/**
 * Retorna true se o conteúdo 'novo' deve ficar antes de 'atual' (maior prioridade).
 */
bool ListaDupla::comparar(const Conteudo& novo, const Conteudo& atual) const {
    if (tipo == TipoRanking::VISUALIZACOES) {
        return novo.getNumVisualizacoes() >= atual.getNumVisualizacoes();
    } else { // TipoRanking::ESTRELAS
        return (novo.getMediaEstrelas() > atual.getMediaEstrelas()) || 
               (novo.getMediaEstrelas() == atual.getMediaEstrelas() && 
                novo.getTotalAvaliacoes() >= atual.getTotalAvaliacoes());
    }
}

void ListaDupla::registrarConteudo(Conteudo c) {
    // Se o ranking for de views, simula o incremento
    if (tipo == TipoRanking::VISUALIZACOES) {
        c.incrementarVisualizacao();
    }

    // 1. Verifica se o conteúdo já está na lista para atualizar
    if (cabeca != nullptr) {
        NodoDuplo* atual = cabeca;
        for (int i = 0; i < tamanho; i++) {
            if (atual->dado.getNome() == c.getNome()) {
                atual->dado = c; // Atualiza os dados internos
                
                // Se não for a cabeça, desconectamos temporariamente para reordenar
                if (tamanho > 1 && atual != cabeca) {
                    atual->anterior->proximo = atual->proximo;
                    atual->proximo->anterior = atual->anterior;
                    tamanho--;
                    break; 
                }
                
                // Se for a cabeça, verifica se o segundo elemento agora tem prioridade
                while (cabeca != cabeca->proximo && comparar(cabeca->proximo->dado, cabeca->dado)) {
                    cabeca = cabeca->proximo;
                }
                return;
            }
            atual = atual->proximo;
        }
    }

    // 2. Alocação e inserção do novo nó na posição correta
    NodoDuplo* novoNodo = new NodoDuplo(c);

    if (cabeca == nullptr) {
        cabeca = novoNodo;
        cabeca->proximo = cabeca;
        cabeca->anterior = cabeca;
        tamanho++;
        return;
    }

    // Caso assuma o primeiro lugar (Top #1)
    if (comparar(novoNodo->dado, cabeca->dado)) {
        NodoDuplo* ultimo = cabeca->anterior;
        novoNodo->proximo = cabeca;
        novoNodo->anterior = ultimo;
        cabeca->anterior = novoNodo;
        ultimo->proximo = novoNodo;
        cabeca = novoNodo;
        tamanho++;
    } else {
        // Encontra a posição intermediária ou final
        NodoDuplo* atual = cabeca;
        while (atual->proximo != cabeca && comparar(atual->proximo->dado, novoNodo->dado)) {
            atual = atual->proximo;
        }
        novoNodo->proximo = atual->proximo;
        novoNodo->anterior = atual;
        atual->proximo->anterior = novoNodo;
        atual->proximo = novoNodo;
        tamanho++;
    }

    // 3. Mantém o tamanho dentro do limite
    if (tamanho > limiteMaximo) {
        removerUltimo();
    }
}

void ListaDupla::imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const {
    if (cabeca == nullptr) {
        cout << "Ranking vazio." << endl;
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

    if (tipo == TipoRanking::VISUALIZACOES) {
        cout << "=== CARROSSEL DE DESTAQUES (TOP " << limiteMaximo << ") ===" << endl;
        cout << "Posicao no Ranking: #" << posicao << endl;
        cout << "Nome: " << noAtual->dado.getNome() << endl;
        cout << "Tipo: " << noAtual->dado.getTipoString() << endl;
        cout << "Genero: " << noAtual->dado.getGeneroString() << endl;
        cout << "Views: " << noAtual->dado.getNumVisualizacoes() << endl;
    } else {
        cout << "=== CRITICA E SUCESSO (TOP " << limiteMaximo << " MELHORES NOTAS) ===" << endl;
        cout << "Posicao dos Criticos: #" << posicao << endl;
        cout << "Nome: " << noAtual->dado.getNome() << endl;
        cout << "Tipo: " << noAtual->dado.getTipoString() << endl;
        cout << "Genero: " << noAtual->dado.getGeneroString() << endl;
        cout << "Avaliacao: " << noAtual->dado.getMediaEstrelas() 
             << " / 5.0 (" << noAtual->dado.getTotalAvaliacoes() << " votos)" << endl;
        cout << "Views do Publico: " << noAtual->dado.getNumVisualizacoes() << endl;
    }
    cout << "========================================" << endl;
    cout << "[E] Voltar | [D] Avancar | [M] Menu Principal" << endl;
}

NodoDuplo* ListaDupla::getCabeca() const {
    return cabeca;
}

int ListaDupla::getTamanho() const {
    return tamanho;
}