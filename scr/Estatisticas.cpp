#include "../includes/Estatisticas.hpp"
#include "../includes/ListaCatalogo.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

// Vetores globais constantes que mapeiam os valores numéricos dos Enums para texto puro
const string nomesTipos[5] = {"Filme", "Serie", "Documentario", "Anime", "Outros"};
const string nomesGeneros[6] = {"Acao", "Comedia", "Drama", "Terror", "Ficcao Cientifica", "Outros"};

/**
 * Calcula e exibe o Tipo e o Gênero com maior e menor volume acumulado de visualizações.
 */
void Estatisticas::calcularMaisEMenosRecomendados(ListaCatalogo& catalogo) {
    // Vetores contadores inicializados com zero para acumular as visualizações por categoria
    int viewsPorTipo[5] = {0, 0, 0, 0, 0};
    int viewsPorGenero[6] = {0, 0, 0, 0, 0, 0};

    // Ponteiro auxiliar para percorrer a lista encadeada a partir da cabeça
    Nodo* atual = catalogo.getCabeca();

    // Primeiro Passo: Percorre toda a lista e soma as visualizações nos seus respectivos grupos
    while (atual != nullptr) {
        // O enum class é convertido para int (static_cast) para servir como índice do vetor
        viewsPorTipo[static_cast<int>(atual->dado.getTipo())] += atual->dado.getNumVisualizacoes();
        viewsPorGenero[static_cast<int>(atual->dado.getGenero())] += atual->dado.getNumVisualizacoes();
        
        // Avança para o próximo elemento da lista encadeada
        atual = atual->proximo;
    }

    // Segundo Passo: Descobre o índice do maior e do menor acumulado dentro dos Tipos
    int idxMaisTipo = 0, idxMenosTipo = 0;
    for (int i = 1; i < 5; i++) {
        if (viewsPorTipo[i] > viewsPorTipo[idxMaisTipo]) idxMaisTipo = i;
        if (viewsPorTipo[i] < viewsPorTipo[idxMenosTipo]) idxMenosTipo = i;
    }

    // Terceiro Passo: Descobre o índice do maior e do menor acumulado dentro dos Gêneros
    int idxMaisGenero = 0, idxMenosGenero = 0;
    for (int i = 1; i < 6; i++) {
        if (viewsPorGenero[i] > viewsPorGenero[idxMaisGenero]) idxMaisGenero = i;
        if (viewsPorGenero[i] < viewsPorGenero[idxMenosGenero]) idxMenosGenero = i;
    }

    // Exibe os resultados na tela traduzindo os índices descobertos usando os vetores de strings
    cout << "• Tipo mais recomendado (views): " << nomesTipos[idxMaisTipo] << " (" << viewsPorTipo[idxMaisTipo] << " views)" << endl;
    cout << "• Genero mais recomendado (views): " << nomesGeneros[idxMaisGenero] << " (" << viewsPorGenero[idxMaisGenero] << " views)" << endl;
    cout << "• Tipo menos recomendado (views): " << nomesTipos[idxMenosTipo] << " (" << viewsPorTipo[idxMenosTipo] << " views)" << endl;
    cout << "• Genero menos recomendado (views): " << nomesGeneros[idxMenosGenero] << " (" << viewsPorGenero[idxMenosGenero] << " views)" << endl;
}

/**
 * Identifica o título individual mais assistido dentro de cada Tipo de conteúdo.
 */
void Estatisticas::encontrarMaisAssistidoPorTipo(ListaCatalogo& catalogo){
    // Vetor de ponteiros para armazenar o endereço do Nodo que contém o campeão de views de cada Tipo
    Nodo* maisAssistidoTipo[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};

    Nodo* atual = catalogo.getCabeca();
    
    // Varre o catálogo comparando os picos de visualizações individuais
    while (atual != nullptr) {
        int idxTipo = static_cast<int>(atual->dado.getTipo());
        
        // Se a posição estiver vazia OU o conteúdo atual tiver mais views que o campeão anterior, atualiza o ponteiro
        if (maisAssistidoTipo[idxTipo] == nullptr || atual->dado.getNumVisualizacoes() > maisAssistidoTipo[idxTipo]->dado.getNumVisualizacoes()) {
            maisAssistidoTipo[idxTipo] = atual;
        }
        atual = atual->proximo;
    }

    // Exibe a listagem final mostrando o nome do conteúdo, quantidade de views e a média de estrelas
    cout << "• Titulo mais assistido por TIPO:" << endl;
    for (int i = 0; i < 5; i++) {
        if (maisAssistidoTipo[i] != nullptr && maisAssistidoTipo[i]->dado.getNumVisualizacoes() > 0) {
            cout << "   - " << nomesTipos[i] << ": " << maisAssistidoTipo[i]->dado.getNome() 
                 << " (" << maisAssistidoTipo[i]->dado.getNumVisualizacoes() << " views) - Nota: " 
                 << fixed << setprecision(1) << maisAssistidoTipo[i]->dado.getMediaEstrelas() << " Estrelas" << endl;
        }
    }
}

/**
 * Identifica o título individual mais assistido dentro de cada Gênero do catálogo.
 */
void Estatisticas::encontrarMaisAssistidoPorGenero(ListaCatalogo& catalogo){
    // Vetor de ponteiros para armazenar o endereço do Nodo que contém o campeão de views de cada Gênero
    Nodo* maisAssistidoGenero[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    Nodo* atual = catalogo.getCabeca();
    
    // Varre o catálogo comparando os picos de visualizações de forma linear
    while (atual != nullptr) {
        int idxGenero = static_cast<int>(atual->dado.getGenero());
        
        // Validação idêntica à busca por tipo, mas filtrando pelo índice do Gênero
        if (maisAssistidoGenero[idxGenero] == nullptr || atual->dado.getNumVisualizacoes() > maisAssistidoGenero[idxGenero]->dado.getNumVisualizacoes()) {
            maisAssistidoGenero[idxGenero] = atual;
        }
        atual = atual->proximo;
    }

    // Exibe a listagem dos campeões por gênero formatando a saída de ponto flutuante das estrelas para 1 casa decimal
    cout << "• Titulo mais assistido por GENERO:" << endl;
    for (int i = 0; i < 6; i++) {
        if (maisAssistidoGenero[i] != nullptr && maisAssistidoGenero[i]->dado.getNumVisualizacoes() > 0) {
            cout << "   - " << nomesGeneros[i] << ": " << maisAssistidoGenero[i]->dado.getNome() 
                 << " (" << maisAssistidoGenero[i]->dado.getNumVisualizacoes() << " views) - Nota: " 
                 << fixed << setprecision(1) << maisAssistidoGenero[i]->dado.getMediaEstrelas() << " Estrelas" << endl;
        }
    }
}

/**
 * Percorre toda a estrutura filtrando e exibindo apenas os conteúdos com contador de visualizações igual a zero.
 */
void Estatisticas::listarTitulosNuncaSelecionados(ListaCatalogo& catalogo){
    cout << "• Titulos nunca selecionados:" << endl;
    bool existeNuncaSelecionado = false; // Flag de controle para verificar se a lista não está totalmente vazia
    Nodo* atual = catalogo.getCabeca();
    
    while (atual != nullptr) {
        // Condição de filtro: verifica se o conteúdo nunca recebeu um clique de visualização
        if (atual->dado.getNumVisualizacoes() == 0) {
            cout << "   - [" << atual->dado.getTipoString() << "] " << atual->dado.getNome() 
                 << " | Nota: " << fixed << setprecision(1) << atual->dado.getMediaEstrelas() << " Estrelas (0 avaliacoes)" << endl;
            existeNuncaSelecionado = true;
        }
        atual = atual->proximo;
    }
    // Caso todos os conteúdos cadastrados possuam ao menos 1 visualização
    if (!existeNuncaSelecionado) cout << "   - Nenhum. Todos os titulos ja foram assistidos!" << endl;
}

/**
 * Realiza uma somatória simples de todas as visualizações ativas na plataforma para gerar o volume macro de tráfego.
 */
void Estatisticas::exibirTotaisGerais(ListaCatalogo& catalogo){
    int totalVisualizacoesPlataforma = 0;
    Nodo* atual = catalogo.getCabeca();
    
    // Loop de acumulação linear simples
    while (atual != nullptr) {
        totalVisualizacoesPlataforma += atual->dado.getNumVisualizacoes();
        atual = atual->proximo;
    }

    cout << "• Quantidade total de visualizacoes: " << totalVisualizacoesPlataforma << endl;
    cout << "• Quantidade total de recomendacoes realizadas: " << totalVisualizacoesPlataforma << endl;
}

/**
 *Gere o relatório completo
 */
void Estatisticas::gerarRelatorioGeral(ListaCatalogo& catalogo){
    // Validação de segurança (Guard Clause): Evita processar ponteiros nulos ou listas vazias
    if (catalogo.getCabeca() == nullptr) {
        cout << "Nenhum dado disponivel no catalogo para gerar estatisticas." << endl;
        return;
    }

    // Renderização visual do cabeçalho do menu administrativo
    cout << "\n=============================================" << endl;
    cout << "           ESTATISTICAS DO SISTEMA           " << endl;
    cout << "=============================================" << endl;
    
    // Chamadas encadeadas das funções especialistas de métricas
    calcularMaisEMenosRecomendados(catalogo);
    cout << "---------------------------------------------" << endl;
    
    encontrarMaisAssistidoPorTipo(catalogo);
    cout << "---------------------------------------------" << endl;
    
    encontrarMaisAssistidoPorGenero(catalogo);
    cout << "---------------------------------------------" << endl;
    
    listarTitulosNuncaSelecionados(catalogo);
    cout << "---------------------------------------------" << endl;
    
    exibirTotaisGerais(catalogo);
    cout << "=============================================" << endl;
}