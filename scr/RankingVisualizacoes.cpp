#include "../includes/RankingVisualizacoes.hpp"
#include "../includes/NodoDuplo.hpp"
#include <iostream>

using namespace std;

/**
 * Construtor da Lista de Ranking por Visualizações.
 */
RankingVisualizacoes::RankingVisualizacoes() {
    cabeca = nullptr;
    tamanho = 0;
}

/**
 * Destrutor do Ranking.
 */
RankingVisualizacoes::~RankingVisualizacoes() {
    if (cabeca == nullptr) return;

    NodoDuplo* atual = cabeca;
    for (int i = 0; i < tamanho; i++) {
        NodoDuplo* prox = atual->proximo; // Linha 26 corrigida com sucesso
        delete atual; // Liberação de memória Heap nodo por nodo
        atual = prox;
    }
    cabeca = nullptr;
}

/**
 * Remove o último elemento da estrutura circular (o conteúdo com o menor número de views).
 */
void RankingVisualizacoes::removerUltimo() {
    if (cabeca == nullptr) return;

    // Em uma lista circular dupla, o ponteiro 'anterior' da cabeça mapeia diretamente o último nó
    NodoDuplo* ultimo = cabeca->anterior;
    if (cabeca == ultimo) {
        // CASO 1: Há apenas um elemento único na lista
        delete cabeca;
        cabeca = nullptr;
    } else {
        // CASO 2: Desconecta o último nó ajustando o penúltimo para fechar o elo com a cabeça
        NodoDuplo* penultimo = ultimo->anterior;
        penultimo->proximo = cabeca;
        cabeca->anterior = penultimo;
        delete ultimo;
    }
    tamanho--; // Decrementa o controle de registros ativos
}

/**
 * Insere ou atualiza a posição de um conteúdo no ranking com base no seu volume de acessos.
 */
void RankingVisualizacoes::registrarVisualizacao(Conteudo c) {
    c.incrementarVisualizacao(); 

    // PRIMEIRO PASSO: Varre a lista circular para validar se o título já se encontra no ranking
    if (cabeca != nullptr) {
        NodoDuplo* atual = cabeca;
        for (int i = 0; i < tamanho; i++) {
            if (atual->dado.getNome() == c.getNome()) {
                atual->dado = c; // Atualiza o objeto interno clonado com a nova contagem de acessos
                
                // Se o nó atualizado não for a cabeça, desconecta ele temporariamente da corrente 
                // para que o algoritmo descubra sua nova posição ordenada
                if (tamanho > 1 && atual != cabeca) {
                    atual->anterior->proximo = atual->proximo;
                    atual->proximo->anterior = atual->anterior;
                    tamanho--;
                    break; // Aborta a varredura para seguir para o fluxo de reajuste de posição
                }
                
                // Trata a subida dinâmica se a nova contagem de acessos ultrapassar o atual líder (Top #1)
                while (cabeca != cabeca->proximo && cabeca->proximo->dado.getNumVisualizacoes() > cabeca->dado.getNumVisualizacoes()) {
                    cabeca = cabeca->proximo;
                }
                return;
            }
            atual = atual->proximo;
        }
    }

    // SEGUNDO PASSO: Se o conteúdo não estava no ranking, aloca um novo nó duplo na memória
    NodoDuplo* novoNodo = new NodoDuplo(c);

    // CASO 1: A estrutura de ranking está totalmente vazia
    if (cabeca == nullptr) {
        cabeca = novoNodo;
        cabeca->proximo = cabeca;  // O nó fecha o circuito apontando para si mesmo
        cabeca->anterior = cabeca; // Ambas as direções apontam para a origem inicial
        tamanho++;
        return;
    }

    // CASO 2: O novo elemento possui mais views que o atual líder e deve assumir a cabeça (Top #1)
    if (novoNodo->dado.getNumVisualizacoes() >= cabeca->dado.getNumVisualizacoes()) {
        NodoDuplo* ultimo = cabeca->anterior;
        novoNodo->proximo = cabeca;
        novoNodo->anterior = ultimo;
        cabeca->anterior = novoNodo;
        ultimo->proximo = novoNodo;
        cabeca = novoNodo; // Atualiza o ponteiro de entrada para o novo campeão de acessos
        tamanho++;
    } else {
        // CASO 3: Busca linear para inserção ordenada no meio ou final do ranking circular
        NodoDuplo* atual = cabeca;
        while (atual->proximo != cabeca && atual->proximo->dado.getNumVisualizacoes() > novoNodo->dado.getNumVisualizacoes()) {
            atual = atual->proximo;
        }
        // Realiza o encaixe e a costura de ponteiros duplos entre 'atual' e 'atual->proximo'
        novoNodo->proximo = atual->proximo;
        novoNodo->anterior = atual;
        atual->proximo->anterior = novoNodo;
        atual->proximo = novoNodo;
        tamanho++;
    }

    // TERCEIRO PASSO: Garante a aplicação do limite do ranking baseado na constante configurada
    if (tamanho > LIMITE_RANKING) {
        removerUltimo();
    }
}

/**
 * Renderiza a interface do ranking simulando uma tela de carrossel interativo.
 */
void RankingVisualizacoes::imprimirCarrossel(NodoDuplo*& noAtual, char direcao) const {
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

    // Varre sequencialmente o ranking para calcular de forma exata a posição ordinal (#) do registro ativo
    int posicao = 1;
    NodoDuplo* buscaPosicao = cabeca;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->proximo;
    }

    // Impressão limpa dos metadados do nó ativo no console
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