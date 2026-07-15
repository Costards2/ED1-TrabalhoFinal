#include "../includes/RankingEstrelas.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

// Construtor: apenas chama o construtor da classe base (ListaDupla) para inicializar os ponteiros zerados
RankingEstrelas::RankingEstrelas() : ListaDupla() {}

// Sobrescreve o método 'inserir' para aplicar as regras de ordenação de notas e votos
void RankingEstrelas::inserir(Conteudo c) {
    // 1º PASSO: Varre o ranking para ver se o filme já existe. Se sim, atualiza a nota antiga
    if (inicio != nullptr) {
        nodo2* aux = inicio;
        for (int i = 0; i < tamanho; i++) {
            if (aux->dado.getNome() == c.getNome()) {
                aux->dado = c; // Sobrescreve os dados antigos
                
                // Se o filme atualizado não for a cabeça do ranking, desconecta temporariamente
                // o nó da corrente para o algoritmo achar o novo lugar correto dele
                if (tamanho > 1 && aux != inicio) {
                    aux->ant->prox = aux->prox;
                    aux->prox->ant = aux->ant;
                    tamanho--;
                    break;
                }
                
                // Caso a nota nova seja absurdamente boa, garante que ele vire o Top #1 (rotaciona a cabeça)
                while (inicio != inicio->prox && inicio->prox->dado.getMediaEstrelas() > inicio->dado.getMediaEstrelas()) {
                    inicio = inicio->prox;
                }
                atual = inicio; // Sincroniza o ponteiro de navegação
                return;
            }
            aux = aux->prox;
        }
    }

    // 2º PASSO: Se o filme é novo no ranking, cria um novo nó na memória heap
    nodo2* novoNodo = new nodo2();
    novoNodo->dado = c;

    // Se o ranking estiver completamente zerado, o nó aponta para ele mesmo fechando o círculo
    if (inicio == nullptr) {
        inicio = novoNodo;
        inicio->prox = inicio;
        inicio->ant = inicio;
        atual = inicio;
        tamanho++;
        return;
    }

    // Regra de Ordenação: Maior nota ganha. Se empatar em estrelas, quem tem mais votos fica na frente.
    bool eMaiorOuIgual = (novoNodo->dado.getMediaEstrelas() > inicio->dado.getMediaEstrelas()) || 
                         (novoNodo->dado.getMediaEstrelas() == inicio->dado.getMediaEstrelas() && 
                          novoNodo->dado.getTotalAvaliacoes() >= inicio->dado.getTotalAvaliacoes());

    // Se o novo conteúdo for melhor que o atual Top #1, assume a cabeça do ranking
    if (eMaiorOuIgual) {
        nodo2* ultimo = inicio->ant;
        novoNodo->prox = inicio;
        novoNodo->ant = ultimo;
        inicio->ant = novoNodo;
        ultimo->prox = novoNodo;
        inicio = novoNodo; // Nova liderança!
    } else {
        // Senão, varre a lista para encaixar ele de forma ordenada no meio ou final
        nodo2* aux = inicio;
        while (aux->prox != inicio) {
            bool proximoEMelhor = (aux->prox->dado.getMediaEstrelas() > novoNodo->dado.getMediaEstrelas()) ||
                                  (aux->prox->dado.getMediaEstrelas() == novoNodo->dado.getMediaEstrelas() && 
                                   aux->prox->dado.getTotalAvaliacoes() > novoNodo->dado.getTotalAvaliacoes());
            if (!proximoEMelhor) break; // Achou o lugar!
            aux = aux->prox;
        }
        // Faz a "costura" dos ponteiros duplos entre o 'aux' e o próximo
        novoNodo->prox = aux->prox;
        novoNodo->ant = aux;
        aux->prox->ant = novoNodo;
        aux->prox = novoNodo;
    }
    tamanho++;

    // Se passou do limite de itens configurados para o TOP de notas, joga o pior fora
    if (tamanho > LIMITE_RANKING_NOTAS) {
        removerUltimo(); // Método herdado diretamente da classe mãe ListaDupla!
    }
    atual = inicio; // Sempre reseta o ponteiro de exibição no primeiro colocado
}

// Imprime a tela do carrossel do ranking de notas
void RankingEstrelas::imprimirCarrossel(nodo2*& noAtual, char direcao) const {
    if (inicio == nullptr) {
        cout << "Ranking de avaliacoes vazio." << endl;
        return;
    }

    // Começa exibindo o Top #1 se estiver abrindo a tela agora
    if (noAtual == nullptr) {
        noAtual = inicio;
    } else {
        // Navega de acordo com a tecla que o usuário digitou
        if (direcao == 'D' || direcao == 'd') {
            noAtual = noAtual->prox;
        } else if (direcao == 'E' || direcao == 'e') {
            noAtual = noAtual->ant;
        }
    }

    // Descobre numericamente qual a colocação real (#) do nó atual na lista
    int posicao = 1;
    nodo2* buscaPosicao = inicio;
    while (buscaPosicao != noAtual) {
        posicao++;
        buscaPosicao = buscaPosicao->prox;
    }

    // Imprime os metadados bonitinhos na tela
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