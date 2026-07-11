#ifndef ESTATISTICAS_HPP
#define ESTATISTICAS_HPP

#include "ListaCatalogo.hpp"
#include <string>

class Estatisticas {
public:
    // Vetores auxiliares para mapeamento de texto na interface
    const std::string nomesTipos[5] = {"Filme", "Serie", "Documentario", "Anime", "Outros"};
    const std::string nomesGeneros[6] = {"Acao", "Comedia", "Drama", "Terror", "Ficcao Cientifica", "Outros"};

    // Metodos de estatistica
    void calcularMaisEMenosRecomendados(ListaCatalogo& catalogo);
    void encontrarMaisAssistidoPorTipo(ListaCatalogo& catalogo);
    void encontrarMaisAssistidoPorGenero(ListaCatalogo& catalogo);
    void listarTitulosNuncaSelecionados(ListaCatalogo& catalogo);
    void exibirTotaisGerais(ListaCatalogo& catalogo);

    // Metodo esatisticas gerais 
    void gerarRelatorioGeral(ListaCatalogo& catalogo);
};

#endif // ESTATISTICAS_HPP