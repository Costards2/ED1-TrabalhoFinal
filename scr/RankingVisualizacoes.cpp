#include "../includes/RankingVisualizacoes.hpp"
#include <iostream>

using namespace std;

// Construtor: inicializa a classe base para limpar e preparar os ponteiros
RankingVisualizacoes::RankingVisualizacoes() : ListaDupla() {}

// Sobrescreve o método 'inserir' para aplicar as regras de ordenação de visualizações
void RankingVisualizacoes::inserir(Conteudo c) {
    // 1º PASSO: Procura se o filme já está no ranking para atualizar o número de views
    if (inicio != nullptr) {
        nodo2* aux = inicio;
        for (int i = 0; i < tamanho; i++) {
            if (aux->dado.getNome() == c.getNome()) {
                aux->dado = c; // Copia a nova quantidade de visualizações
                
                // Se não for o primeiro colocado, tira ele dali provisoriamente para
                // achar a nova posição dele de acordo com o boost de views
                if (tamanho > 1 && aux != inicio) {
                    aux->ant->prox = aux->prox;
                    aux->prox->ant = aux->ant;
                    tamanho--;
                    break;
                }
                
                // Se a nova contagem superou o líder antigo, faz a rotação da cabeça
                while (inicio != inicio->prox && inicio->prox->dado.getNumVisualizacoes() > inicio->dado.getNumVisualizacoes()) {
                    inicio = inicio->prox;
                }
                atual = inicio;
                return;
            }
            aux = aux->prox;
        }
    }

    // 2º PASSO: Aloca um novo nó duplo para o filme estreante do ranking
    nodo2* novoNodo = new nodo2();
    novoNodo->dado = c;

    // Se o ranking estiver zerado, aponta para si mesmo em círculo
    if (inicio == nullptr) {
        inicio = novoNodo;
        inicio->prox = inicio;
        inicio->ant = inicio;
        atual = inicio;
        tamanho++;
        return;
    }

    // Regra de Ordenação: Quem tiver mais visualizações fica por cima
    if (novoNodo->dado.getNumVisualizacoes() >= inicio->dado.getNumVisualizacoes()) {
        nodo2* ultimo = inicio->ant;
        novoNodo->prox = inicio;
        novoNodo->ant = ultimo;
        inicio->ant = novoNodo;
        ultimo->prox = novoNodo;
        inicio = novoNodo; // Assume a ponta do ranking
    } else {
        // Varre a lista sequencialmente até achar a posição exata dele
        nodo2* aux = inicio;
        while (aux->prox != inicio && aux->prox->dado.getNumVisualizacoes() > novoNodo->dado.getNumVisualizacoes()) {
            aux = aux->prox;
        }
        // Encaixa o nó conectando os ponteiros corretos
        novoNodo->prox = aux->prox;
        novoNodo->ant = aux;
        aux->prox->ant = novoNodo;
        aux->prox = novoNodo;
    }
    tamanho++;

    // Se o ranking estourou o limite máximo do TOP, apaga o último (menos visto)
    if (tamanho > LIMITE_RANKING) {
        removerUltimo(); // Chama o método da classe mãe ListaDupla!
    }
    atual = inicio; // Reseta o cursor de navegação para o começo do ranking
}

// Imprime o carrossel dos filmes mais assistidos
void RankingVisualizacoes::imprimirCarrossel(nodo2*& noAtual, char direcao) const {
    if (inicio == nullptr) {
        cout << "Ranking vazio." << endl;
        return;
    }

    // Se iniciou agora a navegação, foca no Top #1
    if (noAtual == nullptr) {
        noAtual = inicio;
    } else {
        // Altera o ponteiro conforme o comando inserido
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->prox;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->ant;
        }
    }

    // Descobre a colocação ordinal dele com base na distância do início
    int posicao = 1;
    nodo2* buscaPosicao = inicio;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->prox;
    }

    // Formatação visual limpa e bacana
    cout << "=== CARROSSEL DE DESTAQUES (TOP " << LIMITE_RANKING << ") ===" << endl;
    cout << "Posicao no Ranking: #" << posicao << endl;
    cout << "Nome: " << noAtual->dado.getNome() << endl;
    cout << "Tipo: " << noAtual->dado.getTipoString() << endl;
    cout << "Genero: " << noAtual->dado.getGeneroString() << endl;
    cout << "Views: " << noAtual->dado.getNumVisualizacoes() << endl;
    cout << "========================================" << endl;
    cout << "[E] Voltar | [D] Avancar | [M] Menu Principal" << endl;
}