#ifndef ESTATISTICAS_HPP
#define ESTATISTICAS_HPP

#include <string>

class Lista;

class Estatisticas {
public:
    void calcularMaisEMenosRecomendados(Lista& catalogo);
    void encontrarMaisAssistidoPorTipo(Lista& catalogo);
    void encontrarMaisAssistidoPorGenero(Lista& catalogo);
    void listarTitulosNuncaSelecionados(Lista& catalogo);
    void exibirTotaisGerais(Lista& catalogo);
    void gerarRelatorioGeral(Lista& catalogo);
};

#endif // ESTATISTICAS_HPP