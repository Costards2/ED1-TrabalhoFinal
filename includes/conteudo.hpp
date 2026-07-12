#ifndef CONTEUDO_HPP
#define CONTEUDO_HPP

#include <string>

enum class Tipo {
    FILME,
    SERIE,
    DOCUMENTARIO,
    ANIME,
    OUTROS
};

enum class Genero {
    ACAO,
    COMEDIA,
    DRAMA,
    TERROR,
    FICCAO_CIENTIFICA,
    OUTROS
};

class Conteudo {
private:
    std::string nome;
    Tipo tipo;
    Genero genero;
    int anoLancamento;
    int numVisualizacoes;
    double somaEstrelas;     
    int totalAvaliacoes;     

public:
    Conteudo();
    Conteudo(std::string nome, Tipo tipo, Genero genero, int anoLancamento);
    
    // Construtor completo adicionado para carregar dados do arquivo txt
    Conteudo(std::string nome, Tipo tipo, Genero genero, int anoLancamento, int numVisualizacoes, double somaEstrelas, int totalAvaliacoes);

    std::string getNome() const;
    void setNome(const std::string& novoNome);

    Tipo getTipo() const;
    std::string getTipoString() const; 
    void setTipo(Tipo novoTipo);

    Genero getGenero() const;
    std::string getGeneroString() const; 
    void setGenero(Genero novoGenero);

    int getAnoLancamento() const;
    void setAnoLancamento(int ano);

    int getNumVisualizacoes() const;
    void setNumVisualizacoes(int views);
    
    void incrementarVisualizacao();

    void avaliarConteudo(double estrelas); 
    double getMediaEstrelas() const;       
    int getTotalAvaliacoes() const;
    double getSomaEstrelas() const;
};

#endif // CONTEUDO_HPP