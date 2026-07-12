#include "../includes/RankingEstrelas.hpp"
#include "../includes/NodoDuplo.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

/**
 * Construtor da Lista de Ranking.

 */
RankingEstrelas::RankingEstrelas() {
    cabeca = nullptr;
    tamanho = 0;
}

/**
 * Destrutor do Ranking.
 */
RankingEstrelas::~RankingEstrelas() {
    if (cabeca == nullptr) return;

    NodoDuplo* atual = cabeca;
    for (int i = 0; i < tamanho; i++) {
        NodoDuplo* prox = atual->proximo;
        delete atual; // Desalocação manual de memória
        atual = prox;
    }
    cabeca = nullptr;
}

/**
 * Remove o último elemento do ranking (o conteúdo com a pior nota da lista).
 */
void RankingEstrelas::removerUltimo() {
    if (cabeca == nullptr) return;

    // Em listas circulares duplas, o anterior da cabeça é, nativamente, o último elemento
    NodoDuplo* ultimo = cabeca->anterior;
    
    if (cabeca == ultimo) {
        // CASO 1: A lista possui apenas um único elemento
        delete cabeca;
        cabeca = nullptr;
    } else {
        // CASO 2: Ajusta os ponteiros do penúltimo elemento para fechar o círculo com a cabeça
        NodoDuplo* penultimo = ultimo->anterior;
        penultimo->proximo = cabeca;
        cabeca->anterior = penultimo;
        delete ultimo;
    }
    tamanho--; // Atualiza o tamanho do mapa de registros
}

/**
 * Registra um novo conteúdo ou atualiza um item existente no ranking de notas.
 */
void RankingEstrelas::registrarAvaliacao(Conteudo c) {
    // PRIMEIRO PASSO: Verifica se o filme já existia no ranking para atualizar seus dados históricos
    if (cabeca != nullptr) {
        NodoDuplo* atual = cabeca;
        for (int i = 0; i < tamanho; i++) {
            if (atual->dado.getNome() == c.getNome()) {
                atual->dado = c; // Atualiza o objeto interno com a nova nota computada
                
                // Se houver necessidade de reordenar o ranking por causa da nova nota,
                // removemos temporariamente o nó para reinseri-lo na posição correta
                if (tamanho > 1 && atual != cabeca) {
                    atual->anterior->proximo = atual->proximo;
                    atual->proximo->anterior = atual->anterior;
                    tamanho--;
                    break;
                }
                
                // Validação de segurança para rotação da cabeça se a nota antiga superou o topo
                while (cabeca != cabeca->proximo && cabeca->proximo->dado.getMediaEstrelas() > cabeca->dado.getMediaEstrelas()) {
                    cabeca = cabeca->proximo;
                }
                return;
            }
            atual = atual->proximo;
        }
    }

    // SEGUNDO PASSO: Se o conteúdo é novo no ranking, aloca um novo nó duplo
    NodoDuplo* novoNodo = new NodoDuplo(c);

    // CASO 1: O ranking está totalmente vazio
    if (cabeca == nullptr) {
        cabeca = novoNodo;
        cabeca->proximo = cabeca;   // Aponta para si mesmo para iniciar a circularidade
        cabeca->anterior = cabeca;  // Aponta para si mesmo em ambas as direções
        tamanho++;
        return;
    }

    // Critério de Ordenação: Maior Média de Estrelas. 
    // Critério de Desempate: Maior número de avaliações acumuladas (votos).
    bool eMaiorOuIgual = (novoNodo->dado.getMediaEstrelas() > cabeca->dado.getMediaEstrelas()) || 
                         (novoNodo->dado.getMediaEstrelas() == cabeca->dado.getMediaEstrelas() && 
                          novoNodo->dado.getTotalAvaliacoes() >= cabeca->dado.getTotalAvaliacoes());

    // CASO 2: O novo elemento deve assumir a liderança (Cabeça do Ranking)
    if (eMaiorOuIgual) {
        NodoDuplo* ultimo = cabeca->anterior;
        novoNodo->proximo = cabeca;
        novoNodo->anterior = ultimo;
        cabeca->anterior = novoNodo;
        ultimo->proximo = novoNodo;
        cabeca = novoNodo; // Atualiza o ponteiro de início do ranking
        tamanho++;
    } else {
        // CASO 3: Varre o ranking para encontrar a posição intermediária ou final correta
        NodoDuplo* atual = cabeca;
        while (atual->proximo != cabeca) {
            bool proximoEMelhor = (atual->proximo->dado.getMediaEstrelas() > novoNodo->dado.getMediaEstrelas()) ||
                                  (atual->proximo->dado.getMediaEstrelas() == novoNodo->dado.getMediaEstrelas() && 
                                   atual->proximo->dado.getTotalAvaliacoes() > novoNodo->dado.getTotalAvaliacoes());
            if (!proximoEMelhor) break;
            atual = atual->proximo;
        }
        // Faz a costura de ponteiros duplos para encaixar o nó na posição localizada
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

/**
 * Responsável o ranking no console simulando uma interface de carrossel.
 */
void RankingEstrelas::imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const {
    if (cabeca == nullptr) {
        cout << "Ranking de avaliacoes vazio." << endl;
        return;
    }

    // Se for o primeiro acesso da sessão, inicializa o ponteiro iterador na liderança do ranking
    if (noAtual == nullptr) {
        noAtual = cabeca;
    } else {
        // Move o ponteiro iterador passado por referência de acordo com a tecla capturada
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->proximo;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->anterior;
        }
    }

    // Loop interno para descobrir numericamente a posição real (#) do nó atual na tela
    int posicao = 1;
    NodoDuplo* buscaPosicao = cabeca;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->proximo;
    }

    // Saída formatada dos dados do carrossel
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