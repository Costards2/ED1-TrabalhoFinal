#ifndef ESTATISTICAS_HPP
#define ESTATISTICAS_HPP

#include <string>

// Forward Declaration para evitar loop de inclusão
class ListaCatalogo;

class Estatisticas {
public:
    void calcularMaisEMenosRecomendados(ListaCatalogo& catalogo);
    void encontrarMaisAssistidoPorTipo(ListaCatalogo& catalogo);
    void encontrarMaisAssistidoPorGenero(ListaCatalogo& catalogo);
    void listarTitulosNuncaSelecionados(ListaCatalogo& catalogo);
    void exibirTotaisGerais(ListaCatalogo& catalogo);
    void gerarRelatorioGeral(ListaCatalogo& catalogo);
};

#endif // ESTATISTICAS_HPP