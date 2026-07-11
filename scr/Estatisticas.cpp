#include "../includes/Estatisticas.hpp"
#include "../includes/ListaCatalogo.hpp"
#include <iostream>

using namespace std;

// Definição das constantes de texto que saíram do .hpp para evitar definições múltiplas
const string nomesTipos[5] = {"Filme", "Serie", "Documentario", "Anime", "Outros"};
const string nomesGeneros[6] = {"Acao", "Comedia", "Drama", "Terror", "Ficcao Cientifica", "Outros"};

// Calcula os extremos (maior/menor acumulado de visualizacoes) por categoria
void Estatisticas::calcularMaisEMenosRecomendados(ListaCatalogo& catalogo) {
    int viewsPorTipo[5] = {0, 0, 0, 0, 0};
    int viewsPorGenero[6] = {0, 0, 0, 0, 0, 0};

    // Ajustado de Nodo* para Nodo* para casar com a sua estrutura
    Nodo* atual = catalogo.getCabeca();

    // Cada posição do array mapeia diretamente o valor da Enum convertida para int
    while (atual != nullptr) {
        viewsPorTipo[static_cast<int>(atual->dado.getTipo())] += atual->dado.getNumVisualizacoes();
        viewsPorGenero[static_cast<int>(atual->dado.getGenero())] += atual->dado.getNumVisualizacoes();
        atual = atual->proximo;
    }

    int idxMaisTipo = 0, idxMenosTipo = 0;
    for (int i = 1; i < 5; i++) {
        if (viewsPorTipo[i] > viewsPorTipo[idxMaisTipo]) idxMaisTipo = i;
        if (viewsPorTipo[i] < viewsPorTipo[idxMenosTipo]) idxMenosTipo = i;
    }

    int idxMaisGenero = 0, idxMenosGenero = 0;
    for (int i = 1; i < 6; i++) {
        if (viewsPorGenero[i] > viewsPorGenero[idxMaisGenero]) idxMaisGenero = i;
        if (viewsPorGenero[i] < viewsPorGenero[idxMenosGenero]) idxMenosGenero = i;
    }

    cout << "• Tipo mais recomendado (views): " << nomesTipos[idxMaisTipo] << " (" << viewsPorTipo[idxMaisTipo] << " views)" << endl;
    cout << "• Genero mais recomendado (views): " << nomesGeneros[idxMaisGenero] << " (" << viewsPorGenero[idxMaisGenero] << " views)" << endl;
    cout << "• Tipo menos recomendado (views): " << nomesTipos[idxMenosTipo] << " (" << viewsPorTipo[idxMenosTipo] << " views)" << endl;
    cout << "• Genero menos recomendado (views): " << nomesGeneros[idxMenosGenero] << " (" << viewsPorGenero[idxMenosGenero] << " views)" << endl;
}

// Varre a lista linear procurando o maior pico de views dentro de cada tipo
void Estatisticas::encontrarMaisAssistidoPorTipo(ListaCatalogo& catalogo){
    Nodo* maisAssistidoTipo[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};

    Nodo* atual = catalogo.getCabeca();
    while (atual != nullptr) {
        int idxTipo = static_cast<int>(atual->dado.getTipo());
        
        if (maisAssistidoTipo[idxTipo] == nullptr || atual->dado.getNumVisualizacoes() > maisAssistidoTipo[idxTipo]->dado.getNumVisualizacoes()) {
            maisAssistidoTipo[idxTipo] = atual;
        }
        atual = atual->proximo;
    }

    cout << "• Titulo mais assistido por TIPO:" << endl;
    for (int i = 0; i < 5; i++) {
        if (maisAssistidoTipo[i] != nullptr && maisAssistidoTipo[i]->dado.getNumVisualizacoes() > 0) {
            cout << "   - " << nomesTipos[i] << ": " << maisAssistidoTipo[i]->dado.getNome() 
                 << " (" << maisAssistidoTipo[i]->dado.getNumVisualizacoes() << " views)" << endl;
        }
    }
}

// Varre a lista linear procurando o maior pico de views dentro de cada genero
void Estatisticas::encontrarMaisAssistidoPorGenero(ListaCatalogo& catalogo){
    Nodo* maisAssistidoGenero[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    Nodo* atual = catalogo.getCabeca();
    while (atual != nullptr) {
        int idxGenero = static_cast<int>(atual->dado.getGenero());
        if (maisAssistidoGenero[idxGenero] == nullptr || atual->dado.getNumVisualizacoes() > maisAssistidoGenero[idxGenero]->dado.getNumVisualizacoes()) {
            maisAssistidoGenero[idxGenero] = atual;
        }
        atual = atual->proximo;
    }

    cout << "• Titulo mais assistido por GENERO:" << endl;
    for (int i = 0; i < 6; i++) {
        if (maisAssistidoGenero[i] != nullptr && maisAssistidoGenero[i]->dado.getNumVisualizacoes() > 0) {
            cout << "   - " << nomesGeneros[i] << ": " << maisAssistidoGenero[i]->dado.getNome() 
                 << " (" << maisAssistidoGenero[i]->dado.getNumVisualizacoes() << " views)" << endl;
        }
    }
}

// Filtra e imprime os nodos cujo contador de visualizacao mantem-se zerado
void Estatisticas::listarTitulosNuncaSelecionados(ListaCatalogo& catalogo){
    cout << "• Titulos nunca selecionados:" << endl;
    bool existeNuncaSelecionado = false;
    Nodo* atual = catalogo.getCabeca();
    
    while (atual != nullptr) {
        if (atual->dado.getNumVisualizacoes() == 0) {
            cout << "   - [" << atual->dado.getTipoString() << "] " << atual->dado.getNome() << endl;
            existeNuncaSelecionado = true;
        }
        atual = atual->proximo;
    }
    if (!existeNuncaSelecionado) cout << "   - Nenhum. Todos os titulos ja foram assistidos!" << endl;
}

// Sumariza a atividade macro da plataforma
void Estatisticas::exibirTotaisGerais(ListaCatalogo& catalogo){
    int totalVisualizacoesPlataforma = 0;
    Nodo* atual = catalogo.getCabeca();
    
    while (atual != nullptr) {
        totalVisualizacoesPlataforma += atual->dado.getNumVisualizacoes();
        atual = atual->proximo;
    }

    cout << "• Quantidade total de visualizacoes: " << totalVisualizacoesPlataforma << endl;
    cout << "• Quantidade total de recomendacoes realizadas: " << totalVisualizacoesPlataforma << endl;
}

// Metodo Fachada (Facade): Concentra e organiza a ordem de exibicao do relatorio
void Estatisticas::gerarRelatorioGeral(ListaCatalogo& catalogo){
    if (catalogo.getCabeca() == nullptr) {
        cout << "Nenhum dado disponivel no catalogo para gerar estatisticas." << endl;
        return;
    }

    cout << "\n=============================================" << endl;
    cout << "           ESTATISTICAS DO SISTEMA           " << endl;
    cout << "=============================================" << endl;
    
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